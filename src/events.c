/*
 * events.c - child events: SIGCHLD, self-pipe, waitpid, waiting for input.
 * Owner: M2. Issues #4 and #5.
 *
 * STUB: these placeholders only keep the build working. There is no
 * SIGCHLD handling yet, so finished children are NOT reaped.
 */
#include <time.h>
#include "jobs.h"

int events_init(void)
{
    return 0;
}

void wake_main_loop(void)
{
}

int wait_for_event(int fd, int timeout_ms)
{
    /* Stub behaviour: pretend fd is always ready, or just sleep. */
    if (fd >= 0)
        return 1;
    if (timeout_ms > 0) {
        struct timespec ts = { timeout_ms / 1000, (long)(timeout_ms % 1000) * 1000000L };
        nanosleep(&ts, NULL);
    }
    return 0;
}

void drain_children(void)
{
}
