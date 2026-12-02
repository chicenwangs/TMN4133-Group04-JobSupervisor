/*
 * jobs.c - job table and job launch
 * Owner: M1. Issues #2 and #3.
 */

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include "jobs.h"

static job_t jobs[MAX_JOB_RECORDS];
static int njobs = 0;
static int next_id = 1;

/* Starts a workload and returns its job ID or -1 if the request fails */
int start_job(const char *workload)
{
	if (shutting_down()) {
		fprintf(stderr, "Cannot start job: shutdown in progress\n");
		log_event("FAIL", -1, -1, "shutdown in progress");
		return -1;
	}

	if (workload == NULL ||
		(strcmp(workload, "backup") != 0 &&
		strcmp(workload, "report") != 0 &&
		strcmp(workload, "stubborn") != 0)) {
		fprintf(stderr, "Cannot start job: choose backup, report or stubborn\n");
		log_event("FAIL", -1, -1, "unknown workload");
		return -1;
	}

	if (active_job_count() >= MAX_ACTIVE_JOBS) {
		fprintf(stderr, "Cannot start job: four jobs are already active\n");
		log_event("FAIL", -1, -1, "active job limit reached");
		return -1;
	}

	if (njobs >= MAX_JOB_RECORDS) {
		fprintf(stderr, "Cannot start job: job history is full\n");
		log_event("FAIL", -1, -1, "job history is full");
		return -1;
	}

	char path[sizeof "./workloads/" + WORKLOAD_NAME_LEN];
	snprintf(path, sizeof path, "./workloads/%s", workload);

	pid_t pid = fork();

	if (pid == -1) {
		perror("fork");
		log_event("FAIL", -1, -1, "fork failed");
		return -1;
	}

	if (pid == 0) {
		if (setpgid(0, 0) == -1) {
			perror("setpgid");
			_exit(126);
		}

		execl(path, workload, (char *)NULL);
		fprintf(stderr, "exec %s: %s\n", path, strerror(errno));
		_exit(127);
	}

	/* Set the child's group before returning even if the parent runs first */
	if (setpgid(pid, pid) == -1 && errno != EACCES && errno != ESRCH) {
		perror("setpgid (parent)");
	}

	job_t *job = &jobs[njobs];
	job->id = next_id++;
	job->pid = pid;
	snprintf(job->workload, sizeof job->workload, "%s", workload);
	job->state = JOB_RUNNING;
	njobs++;

	char detail[sizeof "workload=" + WORKLOAD_NAME_LEN];
	snprintf(detail, sizeof detail, "workload=%s", workload);
	log_event("START", job->id, pid, detail);

	printf("Started job %d (pid %ld)\n", job->id, (long)pid);
	return job->id;
}

/* Finds a job by its assigned ID */
job_t *find_job(int id)
{
	for (int i = 0; i < njobs; i++) {
		if (jobs[i].id == id)
			return &jobs[i];
	}
	return NULL;
}

/* Finds the most recent job with the given process ID */
job_t *find_job_by_pid(pid_t pid)
{
	for (int i = njobs - 1; i >= 0; i--) {
		if (jobs[i].pid == pid)
			return &jobs[i];
	}
	return NULL;
}

/* Counts all recorded jobs including finished ones */
int job_count(void)
{
	return njobs;
}

/* Returns the job at a table index or NULL if the index is out of range */
job_t *job_at(int index)
{
	if (index < 0 || index >= njobs)
		return NULL;

	return &jobs[index];
}

/* Counts jobs that are running or paused */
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

/* Returns 1 if the job is running or paused, or 0 otherwise */
int job_is_live(const job_t *job)
{
	return job != NULL && (job->state == JOB_RUNNING || job->state == JOB_PAUSED);
}

/* Returns the text label for a job state */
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
