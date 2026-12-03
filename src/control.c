/*
 * control.c - pause, resume, stop, and shutdown.
 * Owner: M3. Issues #6 and #7.
 *
 * Issue #6 sends the signal and logs the request only. The table state
 * changes later, when M2's drain_children() sees it from waitpid().
 * Issue #7 (shutdown_all) is still a stub.
 */
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include "jobs.h"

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

void shutdown_all(void)
{
    shutdown_started = 1;
    printf("[stub] shutdown_all(): not implemented yet (M3, issue #7)\n");
}

int shutting_down(void)
{
    return shutdown_started;
}
