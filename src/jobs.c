#include <stdio.h>
#include "jobs.h"

static job_t jobs[MAX_JOB_RECORDS];
static int njobs = 0;

int start_job(const char *workload)
{
	printf("[stub] start_job(\"%s\"): not implemented yet (M1, issue #2)\n", workload);
	return -1;
}

job_t *find_job(int id)
{
	for (int i = 0; i < njobs; i++) {
		if (jobs[i].id == id)
			return &jobs[i];
	}
	return NULL;
}

job_t *find_job_by_pid(pid_t pid)
{
	for (int i = njobs - 1; i >= 0; i--) {
		if (jobs[i].pid == pid)
			return &jobs[i];
	}
	return NULL;
}

int job_count(void)
{
	return njobs;
}

job_t *job_at(int index)
{
	if (index < 0 || index >= njobs)
		return NULL;

	return &jobs[index];
}

int active_job_count(void)
{
	int active = 0;

	for (int i = 0; i < njobs; i++) {
		if (job_is_live(&jobs[i])) {
			active++;
		}
	}

	return active;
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
