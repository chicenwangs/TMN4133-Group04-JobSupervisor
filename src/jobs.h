/*
 * jobs.h - the shared contract for JobSupervisor (TMN4133 Group 04).
 *
 * Every module codes against these declarations. Until a teammate's real
 * function is merged, the stub in their file keeps the build working.
 * Change this file only through a pull request that all four members
 * have seen (label: contract).
 *
 *   jobs.c     M1  job table, start_job (fork/exec), workloads
 *   events.c   M2  SIGCHLD, self-pipe, waitpid, waiting
 *   control.c  M3  pause / resume / stop, shutdown
 *   ui.c       M4  menu, --script mode, SIGINT (Ctrl+C)
 *   log.c      M4  jobs.log
 *   main.c     M4  program entry, wires the modules together
 *
 * Who is M1-M4 is listed in README.md (kept out of the code on purpose,
 * since code gets pasted into AI chats).
 */
#ifndef JOBS_H
#define JOBS_H

#include <sys/types.h>

#define MAX_ACTIVE_JOBS    4   /* running + paused at the same time         */
#define MAX_JOB_RECORDS   64   /* records kept per session (bounded history) */
#define WORKLOAD_NAME_LEN 16

typedef enum {
    JOB_RUNNING,
    JOB_PAUSED,
    JOB_EXITED,   /* ended by itself: see exit_code        */
    JOB_KILLED    /* ended by a signal: see term_signal    */
} job_state;

typedef struct {
    int       id;                          /* 1, 2, 3 ... unique per session */
    pid_t     pid;
    char      workload[WORKLOAD_NAME_LEN]; /* "backup", "report", ...        */
    job_state state;
    int       exit_code;                   /* valid when state == JOB_EXITED */
    int       term_signal;                 /* valid when state == JOB_KILLED */
} job_t;

/* ---- jobs.c (M1) ------------------------------------------------------ */
int         start_job(const char *workload); /* new job id, or -1 on error   */
job_t      *find_job(int id);                /* NULL if no such job          */
job_t      *find_job_by_pid(pid_t pid);      /* NULL if not one of ours      */
int         job_count(void);                 /* number of records            */
job_t      *job_at(int index);               /* 0 .. job_count() - 1         */
int         active_job_count(void);          /* running + paused             */
int         job_is_live(const job_t *job);   /* 1 if running or paused       */
const char *job_state_name(job_state state); /* "running", "paused", ...     */

/* ---- events.c (M2) ---------------------------------------------------- */
int  events_init(void);       /* SIGCHLD handler + self-pipe; 0 ok, -1 error */
void wake_main_loop(void);    /* async-signal-safe: may be called from any
                                 signal handler to wake wait_for_event()     */
int  wait_for_event(int fd, int timeout_ms);
                              /* Block until fd is readable (pass -1 for no
                                 fd), a signal wakes us, or timeout_ms passes
                                 (-1 = no timeout). Collects child changes
                                 before returning. Returns 1 if fd is
                                 readable, 0 otherwise, -1 on error.         */
void drain_children(void);    /* collect every pending child change with
                                 waitpid() and update the job table          */

/* ---- control.c (M3) --------------------------------------------------- */
int  pause_job(int id);       /* 0 = request sent, -1 = rejected or failed   */
int  resume_job(int id);
int  stop_job(int id);
void shutdown_all(void);      /* SIGTERM, grace period, SIGKILL fallback,
                                 reap everything, log SHUTDOWN               */
int  shutting_down(void);     /* 1 once shutdown has started                 */

/* ---- log.c (M4) ------------------------------------------------------- */
void log_set_mode(const char *mode);  /* "MENU" or "CLI"                     */
void log_event(const char *event, int id, pid_t pid, const char *detail);
                              /* id / pid: pass -1 when not applicable       */

/* ---- ui.c (M4) -------------------------------------------------------- */
int  sigint_init(void);       /* install the SIGINT (Ctrl+C) handler; 0 ok   */
int  sigint_pending(void);    /* 1 once Ctrl+C has been pressed              */
int  run_menu(void);          /* interactive menu; returns exit status       */
int  run_script(const char *path); /* --script mode; returns exit status     */

#endif /* JOBS_H */
