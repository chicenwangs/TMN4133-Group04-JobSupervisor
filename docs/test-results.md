# Test results (T1-T7)

Add a row as soon as you run a test. Use separate rows when results differ by mode or case (e.g. T2a menu, T2b script). Save screenshots in `docs/evidence/` named by test ID, and paste the matching `jobs.log` lines under the table. Record failures too, then retest after the fix. M1 compiles this into report §3 and Appendix B.

| Test | Owner | Mode and steps | Expected | Actual | Pass/Fail | Evidence |
|---|---|---|---|---|---|---|
| T1 Build and launch | M1 | Ran `gcc --version` and `make -B`. Started `backup` and `report` in one menu session, then selected List. | Build completes without warnings. Each workload receives a distinct job ID and PID. | GCC 15.2.0 built all targets with no warnings and exit code 0. List showed `backup` as job 1 (PID 5368) and `report` as job 2 (PID 5429). | Pass | `docs/evidence/T1-build-launch` |
| T2a Normal and non-zero exits | M1 | 1. Start `backup` and `report` from the menu. 2. Let both finish. 3. Select List and check `jobs.log`. | `backup` exits with code 0 and `report` exits with code 3. | List and `jobs.log` showed exit code 0 for `backup` (PID 5368) and exit code 3 for `report` (PID 5429). | Pass | `docs/evidence/T1-build-launch` |
| T2b Reap while idle | M1 (idle case with M2) | 1. Start `report` from the menu. 2. Leave the menu waiting for input. 3. After 4 seconds, check the child PID with `ps` and read `jobs.log` from a second terminal. | The supervisor reaps the child and logs its exit while the menu waits for input. | `ps` showed no row for PID 14806, and `jobs.log` recorded exit code 3 while the menu was idle. | Pass | `docs/evidence/T2-normal-failed-exits` |
| T2c Exec failure | M1 | 1. Rename `workloads/report` to `workloads/report.bak`. 2. Start `report` from the menu. 3. Select List and check `jobs.log`. | The failed launch is recorded with exit code 127 and the supervisor remains usable. | List still worked and showed job 2 (PID 15302) with exit code 127. `jobs.log` recorded the same PID and code. | Pass | `docs/evidence/T2-normal-failed-exits` |
| T3 Pause and resume | M3 |1. Start two backup jobs from the menu. 2. Pause job 1, run list and ps. 3. Resume job 1, run list and ps|Job 1 reports paused (T in ps) while job 2 stays running (S in ps). After resume, job 1 returns to running (S in ps) and finishes|Job 1 paused and resumed as expected while job 2 kept running; ps and list matched|Pass|`docs/evidence/T3-pause-resume`|
| T4 Stop and reap | M2 | | | | | |
| T5 Ctrl+C and exit | M3 |1. Start backup, paused backup, and stubborn in menu; press Ctrl+C 2. Test menu Exit, script wait + Ctrl+C, script exit, and script EOF. 3. Check ps and jobs.log|All live/paused jobs receive SIGTERM (+ SIGCONT if paused); stubborn is force-killed with SIGKILL (FORCE_KILL in log); no children remain in ps; SHUTDOWN remaining=0 is logged|All jobs terminated and reaped in every mode; ps showed no remaining processes; jobs.log recorded STOP_REQ, FORCE_KILL, and SHUTDOWN remaining=0|Pass|`docs/evidence/T5-ctrlc-exit` |
| T6a Invalid input and capacity | M4 | | | | | |
| T7 Log persistence | M4 | | | | | |

## Log excerpts
T1 (Build and Launch)
```
batrisyia@batrisyia:~/TMN4133-Group04-JobSupervisor$ tail -n 20 jobs.log
2026-12-14 13:40:46  MENU  START      job=1 pid=5368 workload=backup
2026-12-14 13:40:56  MENU  EXIT       job=1 pid=5368 code=0
2026-12-14 13:41:16  MENU  START      job=2 pid=5429 workload=report
2026-12-14 13:41:19  MENU  EXIT       job=2 pid=5429 code=3
2026-12-14 13:41:49  MENU  SHUTDOWN   remaining=0
```

T2a (Normal and non-zero exits)
See the T1 log excerpt above. The menu and `jobs.log` both showed that `backup` (PID 5368) exited with code 0 and `report` (PID 5429) exited with code 3.

T2b (Reap while idle)
```
2026-12-14 14:13:01  MENU  START      job=1 pid=14806 workload=report
2026-12-14 14:13:04  MENU  EXIT       job=1 pid=14806 code=3
```

T2c (Exec failure)
```
2026-12-14 14:21:08  MENU  START      job=2 pid=15302 workload=report
2026-12-14 14:21:08  MENU  EXIT       job=2 pid=15302 code=127
```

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
<!-- ### T4 (stop and reap)
```
paste the exact jobs.log lines here
```
-->

## Defects found

| Date | Test | Problem | Fix (PR) | Retest result |
|---|---|---|---|---|
