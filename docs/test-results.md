# Test results (T1-T7)

Add a row as soon as you run a test. Use separate rows when results differ by mode or case (e.g. T2a menu, T2b script). Save screenshots in `docs/evidence/` named by test ID, and paste the matching `jobs.log` lines under the table. Record failures too, then retest after the fix. M1 compiles this into report §3 and Appendix B.

| Test | Owner | Mode and steps | Expected | Actual | Pass/Fail | Evidence |
|---|---|---|---|---|---|---|
| T1 Build and launch | M1 | | | | | |
| T2 Normal and failed exits | M1 (idle case with M2) | | | | | |
| T3 Pause and resume | M3 |1. Start two backup jobs from the menu. 2. Pause job 1, run list and ps. 3. Resume job 1, run list and ps|Job 1 reports paused (T in ps) while job 2 stays running (S in ps). After resume, job 1 returns to running (S in ps) and finishes|Job 1 paused and resumed as expected while job 2 kept running; ps and list matched|Pass|`docs/evidence/T3-pause-resume`|
| T4 Stop and reap | M2 | Menu, two runs. Run 1: start backup, check ps (S), stop it, check ps. Run 2: start backup, pause it, check ps (T), stop it, check ps; then start report and leave the menu idle until it finishes; check ps for the job and for any children of the supervisor. | Each stopped job is killed (sig=15) and gone from ps, with no zombie (Z). The paused job is stopped too (SIGTERM + SIGCONT). report exits on its own while the menu waits: EXIT code=3 logged, no zombie. | Both backups were killed (sig=15) and disappeared from ps while the supervisor kept running; the paused one showed T before the stop, and the log shows RESUMED then KILLED. report finished while the menu was idle, was logged as EXIT code=3, and the supervisor had no children left. | Pass | [T4 screenshots](evidence/T4-stop-reap/) |
| T5 Ctrl+C and exit | M3 |1. Start backup, paused backup, and stubborn in menu; press Ctrl+C 2. Test menu Exit, script wait + Ctrl+C, script exit, and script EOF. 3. Check ps and jobs.log|All live/paused jobs receive SIGTERM (+ SIGCONT if paused); stubborn is force-killed with SIGKILL (FORCE_KILL in log); no children remain in ps; SHUTDOWN remaining=0 is logged|All jobs terminated and reaped in every mode; ps showed no remaining processes; jobs.log recorded STOP_REQ, FORCE_KILL, and SHUTDOWN remaining=0|Pass|`docs/evidence/T5-ctrlc-exit` |
| T6a Invalid input and capacity | M4 | | | | | |
| T7 Log persistence | M4 | | | | | |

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
T4 (stop and reap):
```
2026-12-14 19:16:13  MENU  START      job=1 pid=969 workload=backup
2026-12-14 19:16:17  MENU  STOP_REQ   job=1 pid=969
2026-12-14 19:16:17  MENU  KILLED     job=1 pid=969 signal=15
2026-12-14 19:22:13  MENU  START      job=1 pid=1058 workload=backup
2026-12-14 19:22:15  MENU  PAUSE_REQ  job=1 pid=1058
2026-12-14 19:22:15  MENU  PAUSED     job=1 pid=1058
2026-12-14 19:23:31  MENU  STOP_REQ   job=1 pid=1058
2026-12-14 19:23:31  MENU  RESUMED    job=1 pid=1058
2026-12-14 19:23:31  MENU  KILLED     job=1 pid=1058 signal=15
2026-12-14 19:26:24  MENU  START      job=2 pid=1079 workload=report
2026-12-14 19:26:27  MENU  EXIT       job=2 pid=1079 code=3
```

## Defects found

| Date | Test | Problem | Fix (PR) | Retest result |
|---|---|---|---|---|
