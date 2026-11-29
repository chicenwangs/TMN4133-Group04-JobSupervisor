/*
 * log.c - timestamped event log (jobs.log).
 * Owner: M4. Issue #10.
 *
 * STUB: prints events to stderr so everyone can call log_event() from day
 * one. Replace with appending timestamped lines to jobs.log.
 */
#include <stdio.h>
#include "jobs.h"

static const char *log_mode = "MENU";

void log_set_mode(const char *mode)
{
    log_mode = mode;
}

void log_event(const char *event, int id, pid_t pid, const char *detail)
{
    fprintf(stderr, "[log stub] %s %s job=%d pid=%ld %s\n",
            log_mode, event, id, (long)pid, detail ? detail : "");
}
