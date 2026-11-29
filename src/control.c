/*
 * control.c - pause, resume, stop, and shutdown.
 * Owner: M3. Issues #6 and #7.
 *
 * STUB: these placeholders only keep the build working.
 */
#include <stdio.h>
#include "jobs.h"

static int shutdown_started = 0;

int pause_job(int id)
{
    printf("[stub] pause_job(%d): not implemented yet (M3, issue #6)\n", id);
    return -1;
}

int resume_job(int id)
{
    printf("[stub] resume_job(%d): not implemented yet (M3, issue #6)\n", id);
    return -1;
}

int stop_job(int id)
{
    printf("[stub] stop_job(%d): not implemented yet (M3, issue #6)\n", id);
    return -1;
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
