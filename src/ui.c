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
#include <ctype.h>
#include <time.h>
#include <signal.h>


static volatile sig_atomic_t g_sigint_flag = 0;
static volatile sig_atomic_t g_sigint_printed = 0;
static void handle_sigint(int sig)
{
	(void)sig;
	g_sigint_flag =1;
	wake_main_loop();
}

int sigint_init(void){
	struct sigaction sa;
	memset(&sa, 0, sizeof sa);
	sa.sa_handler = handle_sigint;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	
	if (sigaction(SIGINT, &sa, NULL) != 0){
		perror("sigaction(SIGINT");
		return -1;
}
return 0;
}

int sigint_pending(void){
	return g_sigint_flag !=0;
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
	printf("\n=== JobSupervisor Menu ===\n");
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

		if (sigint_pending() && !g_sigint_printed){
			printf("ctrl + C received, shutting down...\n");
			fflush(stdout);
	}
	return 0;
}


static char *trim_whitespace(char *s){
	while (*s != '\0' && isspace((unsigned char)*s)) {
		s++;
	}
	size_t len = strlen(s);
	while (len> 0 && isspace((unsigned char)s[len - 1])){
		s[--len] = '\0';
	}
	return s;
}

static long elapsed_ms_monotonic(const struct timespec * start){
	struct timespec now;
	clock_gettime(CLOCK_MONOTONIC, &now);
	long sec = now.tv_sec - start->tv_sec;
	long nsec = now.tv_nsec - start->tv_nsec;
	return sec * 1000L + nsec / 1000000L;
}

static void wait_responsive(int seconds)
{
	if (seconds <=0){
		drain_children();
		return;
	}

	long total_ms = (long)seconds * 1000L;
	struct timespec start;
	clock_gettime(CLOCK_MONOTONIC, &start);
	while (!sigint_pending() && !shutting_down()){
		drain_children();
		long elapsed = elapsed_ms_monotonic(&start);
		long remaining = total_ms - elapsed;
		if (remaining <= 0 ){
			break;
		}
		int step_ms = (remaining > 250L) ? 250 : (int)remaining;
		wait_for_event(-1, step_ms);
		if (sigint_pending()){
			break;
	}
	}
	if (sigint_pending()){
		printf("Ctrl +C received, shutting down...\n");
		fflush(stdout);
	}
	drain_children();
}

static void report_script_error(int line_no, const char *reason)
{
	fprintf(stderr, "LIne %d: %s\n", line_no, reason);
	char detail[256];
	snprintf(detail, sizeof detail, "line=%d %s", line_no, reason);
	log_event("ERROR", -1, -1, detail);
}

int run_script(const char *path){
	log_set_mode("CLI");
	if ((path == NULL) || path[0] == '\0'){
		report_script_error(0, "missing script path");
		return 1;
	}

	FILE *fp = fopen(path, "r");
	if (fp == NULL){
		fprintf(stderr, "jobsupervisor: cannot open script '%s' : %s\n", path, strerror(errno));
		log_event("ERROR", -1, -1, "cannot open script");
		return 1;
	}
	char raw[256];
	int line_no = 0;

	while (!sigint_pending() && !shutting_down())
	{
		drain_children();
		if (fgets(raw, sizeof raw, fp)== NULL){
			break;
		}
		line_no++;
		raw[strcspn(raw, "\r\n")] = '\0';

		char *line = trim_whitespace(raw);
		if (line[0] == '\0' || line[0] == '#'){
			continue;
		}
	

		printf("> %s\n", line);
		fflush(stdout);

		if(strcmp(line, "list") == 0){
			list_jobs_table();
		}else if(strcmp(line, "exit") ==  0){
			break;
		}else if (strncmp(line, "start", 5) == 0 && (line[5] == ' ' || line[5] == '\t')){
			char *arg = trim_whitespace(line +5);
			if (arg[0] == '\0'){
				report_script_error(line_no, "start requires a workload");
			}else{
				start_job(arg);
			}
		}else if(strncmp(line, "pause", 5)== 0 &&
				(line[5] == ' ' || line[5] == '\t')){
			char *arg = trim_whitespace(line +5);
			int id = 0;
			if (parse_int_strict(arg, &id) != 0 || id <= 0 ){
				report_script_error(line_no, "pause requires a positive job ID");
			}else{
				pause_job(id);
			}
		}else if(strncmp(line, "resume", 6) == 0 &&
				(line[6] == ' ' || line[6] == '\t')){
			char *arg = trim_whitespace(line +6);
			int id=0;
			if (parse_int_strict(arg, &id) != 0 || id<= 0){
					report_script_error(line_no, "resume requires a positive job ID");
				}else{
					resume_job(id);
				}
				}else if (strncmp(line, "stop", 4) == 0 &&
						(line[4] == ' ' || line[4] == '\t')){
					char *arg = trim_whitespace(line + 4);
					int id=0;
					if (parse_int_strict(arg, &id) != 0 || id <= 0){
					report_script_error(line_no, "stop requires a positive job ID");
				}else{
					stop_job(id);
				}
				}else if(strncmp(line, "wait", 4) == 0 &&
						(line[4] == ' ' || line[4] == '\t')){
					char *arg = trim_whitespace(line +4);
					int secs =0;
				if (parse_int_strict(arg, &secs) != 0 || secs < 0){
					report_script_error(line_no, "wait requires a positive job ID");
				}else{
					wait_responsive(secs);
					}
				}else{
						report_script_error(line_no, "unknown command");
					}
		if(sigint_pending() && !g_sigint_printed){
			g_sigint_printed = 1;
			printf("ctrl + c received, shutting down...\n");
			fflush(stdout);

		}
		}


drain_children();
fclose(fp);
return 0;
	}

