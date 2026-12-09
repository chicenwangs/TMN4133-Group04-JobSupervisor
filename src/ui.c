/*
 * ui.c - interactive menu, --script mode, and the SIGINT (Ctrl+C) handler.
 * Owner: M4. Issues #8, #9 and #11.
 *
 * STUB: these placeholders only keep the build working.
 */
#include <stdio.h>
#include "jobs.h"
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int sigint_int(void){
	return 0;
}

int sigint_init(void){
	return 0;
}

int sigint_pending(void){
	return 0;
}

static int read_line(char *buf, size_t size){
	drain_children();
	if (sigint_pending() || shutting_down()){
		return -1;
	}

	int ready = wait_for_event(STDIN_FILENO, -1);
	if (sigint_pending() || shutting_down()){
		return -1;
	}
	if (ready == 0){
		return 1;
	}

	if (fgets(buf, (int)size, stdin) == NULL){
		if (feof(stdin)){
			clearerr(stdin);
			if (errno == EINTR || sigint_pending() || shutting_down()){
				return -1;
			}
		}
		return 1;
	}
	buf[strcspn(buf, "\r\n")] = '\0';
	return 0;
}

static int parse_int_strict(const char *s, int *out){
	if (s == NULL || *s == '\0'){
		return -1;
	}
	errno = 0;
	char *end =NULL;
	long val = strtol(s, &end, 10);
	if (errno == ERANGE || end == s || *end != '\0'){
		return -1;
	}

	*out = (int)val;
	return 0;
}

static void print_menu(void){
	printf("\n=== JObSupervisor MEnu ===\n");
	printf("1 Start\n");
	printf("2 List\n");
	printf("3 Pause\n");
	printf("4 Resume\n");
	printf("5 Stop\n");
	printf("6 Exit\n");
	printf("Choice: ");
	fflush(stdout);
}
static void list_jobs_table(void)
{
	drain_children();
	int total = job_count();
	printf("%-4s %-7s %-10s %-8s %s\n", "JOB", "PID", "WORKLOAD", "STATE", "OUTCOME");
	for (int i =0; i <total ; i++){
		const job_t *job = job_at(i);
		if (job == NULL){
			continue;
		}

		char outcome[32];
		if (job->state == JOB_EXITED){
			snprintf(outcome, sizeof outcome, "exit=%d", job->exit_code);
		}else if(job->state == JOB_KILLED){
			snprintf(outcome, sizeof outcome, "sig=%d", job->term_signal);
		}else{
			snprintf(outcome, sizeof outcome, "-");
		}

		printf("%-4d %-7ld %-10s %-8s %s\n",
				job->id,
				(long)job->pid,
				job->workload,
				job_state_name(job->state),
				outcome);
	}
}

static int prompt_job_id(const char *action_label, int *out_id){
	char line[128];
	printf("Job ID tp %s: ", action_label);
	fflush(stdout);

	int rc = read_line(line, sizeof line);
	if (rc <0){
		return -1;
	}

	if (rc>0 || parse_int_strict(line, out_id) != 0 || *out_id <= 0){
		fprintf(stderr, "Invalid job ID\n");
		return 1;
	}
	return 0;
}

int run_menu(void){
	setvbuf(stdin, NULL, _IONBF, 0);
	log_set_mode("MENU");

	char line[128];
	while (!sigint_pending() && !shutting_down()){
		drain_children();
		print_menu();

		int rc = read_line(line, sizeof line);
		if (rc < 0){
			printf("\n");
			break;
		}
		if(rc>0){
			continue;
		}
		int choice = 0;
		if (parse_int_strict(line, &choice) != 0){
			fprintf(stderr, "Invalid choice: enter a number from 1 to 6\n");
			continue;
		}
		switch(choice){
			case 1: {
					printf("Workload (backup, report, stubborn): ");
					fflush(stdout);
					int wrc = read_line(line, sizeof line);
					if (wrc < 0){
						printf("\n");
						return 0;
					}
					if (wrc>0 || line[0] == '\0'){
						fprintf(stderr, "Workload cannot be empty\n");
						break;
					}
				start_job(line);
				break;
				}
			case 2:
				list_jobs_table();
				break;
			case 3: {
					int id =0;
					int prc = prompt_job_id("pause", &id);
					if (prc<0){
						printf("\n");
						return 0;
					}
					if (prc == 0){
						pause_job(id);
					}
					break;
				} 
			case 4: {
					int id =0;
					int prc = prompt_job_id("resume", &id);
					if (prc<0){
						printf("\n");
						return 0;
					}
					if (prc == 0){
						resume_job(id);
					} break;
				}
			case 5: {
					int id;
					int prc = prompt_job_id("stop", &id);
					if (prc<0){
						printf("\n");
						return 0;
					}
					if (prc == 0){
						stop_job(id);
					}
					break;
				}
			case 6: return 0;
default: fprintf(stderr, "Invalid choice: choose 1....6\n");
				break;
		}
	}
	return 0;
}

int run_script(const char *path)
{
		printf("[stub] script mode not implemented yet (M4, issue 9): %s\n", path);
	return 0;
}


