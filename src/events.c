/*
 * events.c - child events: SIGCHLD, self-pipe, waitpid, waiting for input.
 * Owner: M2. Issues #4 and #5.
 *
 * How it fits together:
 *   1. A child changes state (exits, is killed, stops or continues).
 *   2. The kernel sends SIGCHLD. Our handler does almost nothing: it writes
 *      one byte into the self-pipe (wake_main_loop()).
 *   3. The main loop is blocked in poll() inside wait_for_event(). The byte
 *      makes the pipe readable, so poll() returns.
 *   4. wait_for_event() empties the pipe and calls drain_children(), which
 *      collects every pending change with waitpid() and updates the job table
 *      and the log. This runs in normal code, not in the signal handler.
 */
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include "jobs.h"

/* Self-pipe: [0] = read end (polled by the main loop), [1] = write end
 * (written by signal handlers). -1 until events_init() has run. */
static int pipe_fds[2] = { -1, -1 };

/* Make one pipe end non-blocking and close-on-exec. */
static int set_pipe_flags(int fd)
{
    int fl = fcntl(fd, F_GETFL);
    if (fl == -1 || fcntl(fd, F_SETFL, fl | O_NONBLOCK) == -1)
        return -1;

    /* FD_CLOEXEC: the pipe is closed when a child calls exec, so workloads
     * never inherit it. */
    int fdfl = fcntl(fd, F_GETFD);
    if (fdfl == -1 || fcntl(fd, F_SETFD, fdfl | FD_CLOEXEC) == -1)
        return -1;

    return 0;
}

/* Close the self-pipe and mark it unused (used when setup fails). */
static void close_pipe(void)
{
    close(pipe_fds[0]);
    close(pipe_fds[1]);
    pipe_fds[0] = pipe_fds[1] = -1;
}

/* SIGCHLD handler. Only async-signal-safe work is allowed here, so no
 * waitpid(), printf() or log_event(): just wake the main loop. */
static void on_sigchld(int sig)
{
    (void)sig;
    wake_main_loop();
}

int events_init(void)
{
    /* Already set up: calling it again must not leak a second pipe. */
    if (pipe_fds[0] != -1)
        return 0;

    if (pipe(pipe_fds) == -1) {
        perror("pipe");
        return -1;
    }

    if (set_pipe_flags(pipe_fds[0]) == -1 || set_pipe_flags(pipe_fds[1]) == -1) {
        perror("fcntl");
        close_pipe();
        return -1;
    }

    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_sigchld;
    sigemptyset(&sa.sa_mask);
    /* SA_RESTART: interrupted read()/write() calls restart by themselves.
     * No SA_NOCLDSTOP: we want SIGCHLD for stop and continue too, so
     * pause and resume can be confirmed. */
    sa.sa_flags = SA_RESTART;

    if (sigaction(SIGCHLD, &sa, NULL) == -1) {
        perror("sigaction(SIGCHLD)");
        close_pipe();
        return -1;
    }

    return 0;
}

void wake_main_loop(void)
{
    /* Called from signal handlers (SIGCHLD here, SIGINT in ui.c), so it must
     * not change errno for the code that was interrupted. */
    int saved_errno = errno;

    if (pipe_fds[1] != -1) {
        /* If the pipe is full, write() fails with EAGAIN. That's fine: a
         * full pipe already means "wake up". Keeping the result in r avoids
         * a warn_unused_result warning when building with -O2. */
        ssize_t r = write(pipe_fds[1], "x", 1);
        (void)r;
    }

    errno = saved_errno;
}

void drain_children(void)
{
    /* One SIGCHLD can stand for several children (signals of the same type
     * don't queue), so keep calling waitpid() until nothing is left. */
    for (;;) {
        int status;
        pid_t pid = waitpid(-1, &status, WNOHANG | WUNTRACED | WCONTINUED);

        if (pid == 0)
            break;                      /* children exist, none changed */

        if (pid == -1) {
            if (errno == EINTR)
                continue;               /* interrupted by a signal, retry */
            if (errno != ECHILD)        /* ECHILD: no children at all */
                perror("waitpid");
            break;
        }

        /* No printing here: the job table and the log record the change,
         * and the interface (M4) decides what to show and when. */
        job_t *job = find_job_by_pid(pid);
        if (job == NULL)
            continue;                   /* not one of our jobs: ignore */

        char detail[32];

        if (WIFEXITED(status)) {
            job->state = JOB_EXITED;
            job->exit_code = WEXITSTATUS(status);
            snprintf(detail, sizeof detail, "code=%d", job->exit_code);
            log_event("EXIT", job->id, pid, detail);
        } else if (WIFSIGNALED(status)) {
            job->state = JOB_KILLED;
            job->term_signal = WTERMSIG(status);
            snprintf(detail, sizeof detail, "signal=%d", job->term_signal);
            log_event("KILLED", job->id, pid, detail);
        } else if (WIFSTOPPED(status)) {
            job->state = JOB_PAUSED;
            log_event("PAUSED", job->id, pid, "");
        } else if (WIFCONTINUED(status)) {
            job->state = JOB_RUNNING;
            log_event("RESUMED", job->id, pid, "");
        }
    }
}

int wait_for_event(int fd, int timeout_ms)
{
    struct pollfd fds[2];
    int nfds = 1;

    /* poll() skips entries with a negative fd, so this is also safe if
     * events_init() hasn't run. */
    fds[0].fd = pipe_fds[0];
    fds[0].events = POLLIN;
    fds[0].revents = 0;

    if (fd >= 0) {
        fds[1].fd = fd;
        fds[1].events = POLLIN;
        fds[1].revents = 0;
        nfds = 2;
    }

    int r = poll(fds, (nfds_t)nfds, timeout_ms);

    if (r == -1) {
        if (errno != EINTR) {
            perror("poll");
            return -1;
        }
        /* EINTR: a signal arrived during poll(). Treat it as a wake-up.
         * revents is not valid after an error, so clear it. */
        fds[0].revents = 0;
        if (nfds == 2)
            fds[1].revents = 0;
    }

    /* Empty the self-pipe. Several signals may have written several bytes;
     * read until it is empty (EAGAIN, because the pipe is non-blocking). */
    if (pipe_fds[0] != -1) {
        char buf[64];
        while (read(pipe_fds[0], buf, sizeof buf) > 0)
            ;
    }

    /* Always collect child changes, even after a timeout or input wake-up:
     * it's cheap, and it guarantees nothing is left as a zombie. */
    drain_children();

    /* POLLNVAL: one of the fds isn't open (closed or invalid). poll()
     * would return straight away every time, so a caller looping on 0 would
     * spin at 100% CPU. Report it as an error instead. Children were still
     * collected above. */
    if ((fds[0].revents & POLLNVAL) || (nfds == 2 && (fds[1].revents & POLLNVAL))) {
        errno = EBADF;
        return -1;
    }

    /* POLLHUP/POLLERR count as "readable" so the caller's read sees EOF or
     * the error instead of waiting forever. */
    if (nfds == 2 && (fds[1].revents & (POLLIN | POLLHUP | POLLERR)))
        return 1;

    return 0;
}
