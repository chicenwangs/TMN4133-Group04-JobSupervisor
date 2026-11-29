/*
 * jobs.c - job table and job launch.
 * Owner: M1. Issues #2 and #3.
 *
 * STUB: these placeholders only keep the build working. Replace them with
 * the real job table and start_job() (fork, setpgid, exec, _exit on failure).
 */
#include <stdio.h>
#include "jobs.h"

int start_job(const char *workload)
{
    printf("[stub] start_job(\"%s\"): not implemented yet (M1, issue #2)\n", workload);
    return -1;
}

job_t *find_job(int id)
{
    (void)id;
    return NULL;
}

job_t *find_job_by_pid(pid_t pid)
{
    (void)pid;
    return NULL;
}

int job_count(void)
{
    return 0;
}

job_t *job_at(int index)
{
    (void)index;
    return NULL;
}

int active_job_count(void)
{
    return 0;
}

int job_is_live(const job_t *job)
{
    return job != NULL && (job->state == JOB_RUNNING || job->state == JOB_PAUSED);
}

const char *job_state_name(job_state state)
{
    switch (state) {
    case JOB_RUNNING: return "running";
    case JOB_PAUSED:  return "paused";
    case JOB_EXITED:  return "exited";
    case JOB_KILLED:  return "killed";
    }
    return "unknown";
}
