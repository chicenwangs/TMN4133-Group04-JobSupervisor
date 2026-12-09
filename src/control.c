/*
 * control.c - pause, resume, stop, and shutdown.
 * Owner: M3. Issues #6 and #7.
 *
 * Issue #6 sends the signal and logs the request only. The table state
 * changes later, when M2's drain_children() sees it from waitpid().
 * Issue #7 implements shutdown_all() with SIGTERM, grace period, and SIGKILL.
 */
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <time.h>
#include "jobs.h"

#define GRACE_PERIOD_MS 3000
#define REAP_WAIT_MS    1000

static int shutdown_started = 0;

/* Tell the user why this id cannot be signalled. Returns -1. */
static int reject_job(int id)
{
    job_t *job = find_job(id);

    if (job == NULL) {
        fprintf(stderr, "No job with ID %d\n", id);
        return -1;
    }

    if (job->state == JOB_EXITED) {
        fprintf(stderr, "Job %d has finished (exit code %d)\n",
                id, job->exit_code);
        return -1;
    }

    if (job->state == JOB_KILLED) {
        fprintf(stderr, "Job %d has finished (signal %d)\n",
                id, job->term_signal);
        return -1;
    }

    if (!job_is_live(job) || job->pid <= 0) {
        fprintf(stderr, "Job %d has no live process to signal\n", id);
        return -1;
    }

    fprintf(stderr, "Job %d cannot be signalled in its current state\n", id);
    return -1;

}

/*
 * Signal one live child taken from the job table.
 * pid is checked so this can never become kill(0, ...) or kill(-1, ...).
 * man 2 kill: 0 means the signal was sent; -1 means it was not.
 */
static int signal_job(const job_t *job, int sig)
{
    if (job->pid <= 0) {
        fprintf(stderr, "Job %d has no live process to signal\n", job->id);
        return -1;
    }

    if (kill(job->pid, sig) == -1) {
        if (errno == ESRCH) {
            /* Table said it was live, but the process is already gone. */
            fprintf(stderr, "Job %d (pid %ld) is no longer running\n",
                    job->id, (long)job->pid);
            drain_children();
        } else {
            perror("kill");
        }
        return -1;
    }

    return 0;
}

int pause_job(int id)
{
    job_t *job = find_job(id);

    if (job == NULL || !job_is_live(job) || job->pid <= 0)
        return reject_job(id);

    if (job->state != JOB_RUNNING) {
        fprintf(stderr, "Job %d is not running\n", id);
        return -1;
    }

    if (signal_job(job, SIGSTOP) == -1)
        return -1;

    log_event("PAUSE_REQ", job->id, job->pid, NULL);
    printf("Pause requested for job %d (pid %ld)\n", job->id, (long)job->pid);
    return 0;
}

int resume_job(int id)
{
    job_t *job = find_job(id);

    if (job == NULL || !job_is_live(job) || job->pid <= 0)
        return reject_job(id);

    if (job->state != JOB_PAUSED) {
        fprintf(stderr, "Job %d is not paused\n", id);
        return -1;
    }

    if (signal_job(job, SIGCONT) == -1)
        return -1;

    log_event("RESUME_REQ", job->id, job->pid, NULL);
    printf("Resume requested for job %d (pid %ld)\n", job->id, (long)job->pid);
    return 0;
}

int stop_job(int id)
{
    job_t *job = find_job(id);
    int was_paused;

    if (job == NULL || !job_is_live(job) || job->pid <= 0)
        return reject_job(id);

    was_paused = (job->state == JOB_PAUSED);

    /* SIGTERM is pending while the process stays stopped, so a paused
     * job also needs SIGCONT before it can exit. man 7 signal. */
    if (signal_job(job, SIGTERM) == -1)
        return -1;

    log_event("STOP_REQ", job->id, job->pid, NULL);
    printf("Stop requested for job %d (pid %ld)\n", job->id, (long)job->pid);

    if (was_paused && kill(job->pid, SIGCONT) == -1) {
        if (errno == ESRCH) {
            fprintf(stderr, "Job %d (pid %ld) exited before SIGCONT\n",
                    job->id, (long)job->pid);
            drain_children();
        } else {
            perror("kill (SIGCONT)");
        }
    }

    return 0;
}

static long elapsed_ms_since(const struct timespec *start)
{
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return (now.tv_sec - start->tv_sec) * 1000L
         + (now.tv_nsec - start->tv_nsec) / 1000000L;
}

void shutdown_all(void)
{
    struct timespec start;
    char detail[32];
    int i;

    if (shutdown_started)
        return;
    shutdown_started = 1;

    /* 1. Ask every live job to stop (SIGTERM, plus SIGCONT if paused). */
    for (i = 0; i < job_count(); i++) {
        job_t *job = job_at(i);
        int was_paused;

        if (job == NULL || !job_is_live(job) || job->pid <= 0)
            continue;

        was_paused = (job->state == JOB_PAUSED);
        if (signal_job(job, SIGTERM) == 0) {
            log_event("STOP_REQ", job->id, job->pid, NULL);
            if (was_paused && kill(job->pid, SIGCONT) == -1 && errno == ESRCH)
                drain_children();
        }
    }

    /* 2. Wait up to GRACE_PERIOD_MS for all live jobs to exit and be reaped. */
    clock_gettime(CLOCK_MONOTONIC, &start);
    while (active_job_count() > 0) {
        long elapsed = elapsed_ms_since(&start);
        int remaining = (int)(GRACE_PERIOD_MS - elapsed);
        if (remaining <= 0)
            break;
        wait_for_event(-1, remaining);
    }

    /* 3. Force-kill anything still alive, then wait briefly to reap it. */
    if (active_job_count() > 0) {
        for (i = 0; i < job_count(); i++) {
            job_t *job = job_at(i);
            if (job == NULL || !job_is_live(job) || job->pid <= 0)
                continue;
            if (signal_job(job, SIGKILL) == 0)
                log_event("FORCE_KILL", job->id, job->pid, NULL);
        }

        clock_gettime(CLOCK_MONOTONIC, &start);
        while (active_job_count() > 0) {
            long elapsed = elapsed_ms_since(&start);
            int remaining = (int)(REAP_WAIT_MS - elapsed);
            if (remaining <= 0)
                break;
            wait_for_event(-1, remaining);
        }
    }

    /* 4. Log final shutdown summary. */
    snprintf(detail, sizeof detail, "remaining=%d", active_job_count());
    log_event("SHUTDOWN", -1, -1, detail);
}

int shutting_down(void)
{
    return shutdown_started;
}
