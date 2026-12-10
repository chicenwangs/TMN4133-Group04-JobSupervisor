#include<errno.h>
#include<stdio.h>
#include<string.h>
#include<time.h>
#include "jobs.h"

static const char *log_mode = "MENU";
static FILE *log_fp = NULL;
static int log_err_reported = 0;

static void report_log_error(int err){
if (!log_err_reported){
fprintf(stderr, "job supervisor: cannot write jobs.log: %s\n",
strerror(err));
log_err_reported = 1;
}
}

void log_set_mode(const char *mode){
if (mode != NULL){
log_mode = mode;
}
}

void log_event(const char *event, int id, pid_t pid, const char *detail)
{
time_t now;
struct tm *tm_info;
char ts[32];

if(log_fp == NULL){
log_fp = fopen("jobs.log", "a");
if(log_fp == NULL){
report_log_error(errno);
return;
}
}

now = time(NULL);
tm_info = localtime(&now);
if(tm_info != NULL){
strftime(ts, sizeof(ts), "%Y-%m-%d %H:%M:%S", tm_info);
}else{
snprintf(ts, sizeof(ts), "0000-00-00 00:00:00:");
}

if(fprintf(log_fp, "%s  %-5s %-10s",
ts,
log_mode ? log_mode : "MENU",
event ? event : "EVENT") <0){
report_log_error(errno);
return;
}

if(id >=0){
if (fprintf(log_fp, " job=%d", id) < 0)
{
report_log_error(errno);
return;
}
}

if(pid >0){
if(fprintf(log_fp, " pid=%ld", (long)pid) <0){
report_log_error(errno);
return;
}
}

if(detail != NULL && detail[0] != '\0'){
if(fprintf(log_fp, " %s", detail)<0){
report_log_error(errno);
return;
}
}

if(fprintf(log_fp, "\n") < 0 || fflush(log_fp) !=0){
report_log_error(errno);
}
}
