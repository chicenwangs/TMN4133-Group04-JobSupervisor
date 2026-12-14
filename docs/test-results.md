# Test results (T1-T7)

Add a row as soon as you run a test. Use separate rows when results differ by mode or case (e.g. T2a menu, T2b script). Save screenshots in `docs/evidence/` named by test ID, and paste the matching `jobs.log` lines under the table. Record failures too, then retest after the fix. M1 compiles this into report §3 and Appendix B.

| Test | Owner | Mode and steps | Expected | Actual | Pass/Fail | Evidence |
|---|---|---|---|---|---|---|
| T1 Build and launch | M1 | | | | | |
| T2 Normal and failed exits | M1 (idle case with M2) | | | | | |
| T3 Pause and resume | M3 |1. Start two backup jobs from the menu. 2. Pause job 1, run list and ps. 3. Resume job 1, run list and ps|Job 1 reports paused (T in ps) while job 2 stays running (S in ps). After resume, job 1 returns to running (S in ps) and finishes|Job 1 paused and resumed as expected while job 2 kept running; ps and list matched|Pass|`docs/evidence/T3-pause-resume`|
| T4 Stop and reap | M2 | | | | | |
| T5 Ctrl+C and exit | M3 |1. Start backup, paused backup, and stubborn in menu; press Ctrl+C 2. Test menu Exit, script wait + Ctrl+C, script exit, and script EOF. 3. Check ps and jobs.log|All live/paused jobs receive SIGTERM (+ SIGCONT if paused); stubborn is force-killed with SIGKILL (FORCE_KILL in log); no children remain in ps; SHUTDOWN remaining=0 is logged|All jobs terminated and reaped in every mode; ps showed no remaining processes; jobs.log recorded STOP_REQ, FORCE_KILL, and SHUTDOWN remaining=0|Pass|`docs/evidence/T5-ctrlc-exit` |
| T6a Invalid input and capacity | M4 | Menu mode (`./jobsupervisor`): Entered invalid choices (`abc`, `-1`), unknown job ID (`99`), finished job ID (`1`), and attempted a 5th concurrent job. | Clear rejection messages displayed; 5th job rejected; running jobs remain active and unaffected. | Clear rejection messages printed (`Invalid choice`, `No job with ID 99`, `Job has finished`, `four jobs are already active`); 4 active jobs continued without crashing. | Pass | `docs/evidence/T6a-invalid-input` |
| T7 Log persistence | M4 | Executed Session 1 (`./jobsupervisor --script demo.jobs`), then Session 2 (`./jobsupervisor`) without deleting `jobs.log`. | Session 2 appends timestamped events directly below Session 1 without overwriting `jobs.log`. | Session 2 lines appended cleanly below Session 1; timestamps, job IDs, and PIDs matched terminal output. | Pass | `docs/evidence/T7-log-persistence`|

## Log excerpts
T3 (Pause and Resume)
```
scarlett@scarscar:/mnt/c/Users/user/Desktop/SP/Project/TMN4133-Group04-JobSupervisor$ tail -n 15 jobs.log
2026-12-10 22:41:26  MENU  START      job=1 pid=5214 workload=backup
2026-12-10 22:41:29  MENU  START      job=2 pid=5215 workload=backup
2026-12-10 22:41:31  MENU  PAUSE_REQ  job=1 pid=5214
2026-12-10 22:41:31  MENU  PAUSED     job=1 pid=5214
2026-12-10 22:41:34  MENU  RESUME_REQ job=1 pid=5214
2026-12-10 22:41:34  MENU  RESUMED    job=1 pid=5214
2026-12-10 22:41:38  MENU  EXIT       job=1 pid=5214 code=0
2026-12-10 22:41:39  MENU  EXIT       job=2 pid=5215 code=0
2026-12-10 22:42:00  MENU  SHUTDOWN   remaining=0
```

T5 (Ctrl+C and Exit)
Ctrl+C with live jobs (including a paused one) in the menu:
```
scarlett@scarscar:/mnt/c/Users/user/Desktop/SP/Project/TMN4133-Group04-JobSupervisor$ tail -n 13 jobs.log
2026-12-12 10:59:08  MENU  START      job=1 pid=1403 workload=backup
2026-12-12 10:59:11  MENU  START      job=2 pid=1404 workload=backup
2026-12-12 10:59:13  MENU  START      job=3 pid=1405 workload=stubborn
2026-12-12 10:59:15  MENU  PAUSE_REQ  job=2 pid=1404
2026-12-12 10:59:15  MENU  PAUSED     job=2 pid=1404
2026-12-12 10:59:16  MENU  STOP_REQ   job=1 pid=1403
2026-12-12 10:59:16  MENU  STOP_REQ   job=2 pid=1404
2026-12-12 10:59:16  MENU  STOP_REQ   job=3 pid=1405
2026-12-12 10:59:16  MENU  KILLED     job=1 pid=1403 signal=15
2026-12-12 10:59:16  MENU  KILLED     job=2 pid=1404 signal=15
2026-12-12 10:59:19  MENU  FORCE_KILL job=3 pid=1405
2026-12-12 10:59:19  MENU  KILLED     job=3 pid=1405 signal=9
2026-12-12 10:59:19  MENU  SHUTDOWN   remaining=0
```
Ctrl+C with live jobs (including a paused one) in a script during wait:
```
scarlett@scarscar:/mnt/c/Users/user/Desktop/SP/Project/TMN4133-Group04-JobSupervisor$ tail -n 4 jobs.log
2026-12-12 11:02:38  CLI   START      job=1 pid=1467 workload=backup
2026-12-12 11:02:39  CLI   STOP_REQ   job=1 pid=1467
2026-12-12 11:02:39  CLI   KILLED     job=1 pid=1467 signal=15
2026-12-12 11:02:39  CLI   SHUTDOWN   remaining=0
```
Exit on Menu:
```
scarlett@scarscar:/mnt/c/Users/user/Desktop/SP/Project/TMN4133-Group04-JobSupervisor$ tail -n 5 jobs.log
2026-12-10 22:42:00  MENU  SHUTDOWN   remaining=0
2026-12-10 22:45:00  MENU  START      job=1 pid=5266 workload=backup
2026-12-10 22:45:03  MENU  STOP_REQ   job=1 pid=5266
2026-12-10 22:45:03  MENU  KILLED     job=1 pid=5266 signal=15
2026-12-10 22:45:03  MENU  SHUTDOWN   remaining=0
```
Script exit and end of file:
```
scarlett@scarscar:/mnt/c/Users/user/Desktop/SP/Project/TMN4133-Group04-JobSupervisor$ tail -n 8 jobs.log
2026-12-12 21:37:05  CLI   START      job=1 pid=1288 workload=backup
2026-12-12 21:37:05  CLI   START      job=2 pid=1289 workload=stubborn
2026-12-12 21:37:06  CLI   STOP_REQ   job=1 pid=1288
2026-12-12 21:37:06  CLI   STOP_REQ   job=2 pid=1289
2026-12-12 21:37:06  CLI   KILLED     job=1 pid=1288 signal=15
2026-12-12 21:37:09  CLI   FORCE_KILL job=2 pid=1289
2026-12-12 21:37:09  CLI   KILLED     job=2 pid=1289 signal=9
2026-12-12 21:37:09  CLI   SHUTDOWN   remaining=0
```

T7 (Log Persistence)
```
2026-12-11 20:44:47  MENU  RESUME_REQ job=1 pid=9371
2026-12-11 20:44:47  MENU  RESUMED    job=1 pid=9371
2026-12-11 20:44:55  MENU  EXIT       job=1 pid=9371 code=0
2026-12-11 20:45:02  MENU  START      job=5 pid=9890 workload=report
2026-12-11 20:45:05  MENU  EXIT       job=5 pid=9890 code=3
2026-12-11 20:49:25  MENU  STOP_REQ   job=2 pid=9428
2026-12-11 20:49:25  MENU  STOP_REQ   job=3 pid=9454
2026-12-11 20:49:25  MENU  STOP_REQ   job=4 pid=9504
2026-12-11 20:49:26  MENU  RESUMED    job=2 pid=9428
2026-12-11 20:49:26  MENU  KILLED     job=4 pid=9504 signal=15
2026-12-11 20:49:26  MENU  KILLED     job=3 pid=9454 signal=15
2026-12-11 20:49:26  MENU  KILLED     job=2 pid=9428 signal=15
2026-12-11 20:49:26  MENU  SHUTDOWN   remaining=0
2026-12-13 13:51:29  CLI   START      job=1 pid=4657 workload=backup
2026-12-13 13:51:29  CLI   PAUSE_REQ  job=1 pid=4657
2026-12-13 13:51:29  CLI   PAUSED     job=1 pid=4657
2026-12-13 13:51:30  CLI   RESUME_REQ job=1 pid=4657
2026-12-13 13:51:30  CLI   RESUMED    job=1 pid=4657
2026-12-13 13:51:31  CLI   STOP_REQ   job=1 pid=4657
2026-12-13 13:51:31  CLI   KILLED     job=1 pid=4657 signal=15
2026-12-13 13:51:34  CLI   SHUTDOWN   remaining=0
2026-12-13 13:53:19  MENU  START      job=1 pid=4790 workload=report
2026-12-13 13:53:23  MENU  EXIT       job=1 pid=4790 code=3
2026-12-13 13:53:32  MENU  SHUTDOWN   remaining=0
```
<!-- ### T4 (stop and reap)
```
paste the exact jobs.log lines here
```
-->

## Defects found

| Date | Test | Problem | Fix (PR) | Retest result |
|---|---|---|---|---|
