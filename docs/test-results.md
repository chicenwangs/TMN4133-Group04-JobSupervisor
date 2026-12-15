# Test results (T1-T7)

Add a row as soon as you run a test. Use separate rows when results differ by mode or case (e.g. T2a menu, T2b script). Save screenshots in `docs/evidence/` named by test ID, and paste the matching `jobs.log` lines under the table. Record failures too, then retest after the fix. M1 compiles this into report §3 and Appendix B.

| Test | Owner | Mode and steps | Expected | Actual | Pass/Fail | Evidence |
|---|---|---|---|---|---|---|
| T1 Build and launch | M1 | Ran `gcc --version` and `make -B`. Started `backup` and `report` in one menu session, then selected List. | Build completes without warnings. Each workload receives a distinct job ID and PID. | GCC 15.2.0 built all targets with no warnings and exit code 0. List showed `backup` as job 1 (PID 5368) and `report` as job 2 (PID 5429). | Pass | `docs/evidence/T1-build-launch` |
| T2a Normal and non-zero exits | M1 | 1. Start `backup` and `report` from the menu. 2. Let both finish. 3. Select List and check `jobs.log`. | `backup` exits with code 0 and `report` exits with code 3. | List and `jobs.log` showed exit code 0 for `backup` (PID 5368) and exit code 3 for `report` (PID 5429). | Pass | `docs/evidence/T1-build-launch` |
| T2b Reap while idle | M1 (idle case with M2) | 1. Start `report` from the menu. 2. Leave the menu waiting for input. 3. After 4 seconds, check the child PID with `ps` and read `jobs.log` from a second terminal. | The supervisor reaps the child and logs its exit while the menu waits for input. | `ps` showed no row for PID 14806, and `jobs.log` recorded exit code 3 while the menu was idle. | Pass | `docs/evidence/T2-normal-failed-exits` |
| T2c Exec failure | M1 | 1. Rename `workloads/report` to `workloads/report.bak`. 2. Start `report` from the menu. 3. Select List and check `jobs.log`. | The failed launch is recorded with exit code 127 and the supervisor remains usable. | List still worked and showed job 2 (PID 15302) with exit code 127. `jobs.log` recorded the same PID and code. | Pass | `docs/evidence/T2-normal-failed-exits` |
| T3 Pause and resume | M3 |1. Start two backup jobs from the menu. 2. Pause job 1, run list and ps. 3. Resume job 1, run list and ps|Job 1 reports paused (T in ps) while job 2 stays running (S in ps). After resume, job 1 returns to running (S in ps) and finishes|Job 1 paused and resumed as expected while job 2 kept running; ps and list matched|Pass|`docs/evidence/T3-pause-resume`|
| T4 Stop and reap | M2 | Menu, two runs. Run 1: start backup, check ps (S), stop it, check ps. Run 2: start backup, pause it, check ps (T), stop it, check ps; then start report and leave the menu idle until it finishes; check ps for the job and for any children of the supervisor. | Each stopped job is killed (sig=15) and gone from ps, with no zombie (Z). The paused job is stopped too (SIGTERM + SIGCONT). report exits on its own while the menu waits: EXIT code=3 logged, no zombie. | Both backups were killed (sig=15) and disappeared from ps while the supervisor kept running; the paused one showed T before the stop, and the log shows RESUMED then KILLED. report finished while the menu was idle, was logged as EXIT code=3, and the supervisor had no children left. | Pass | [T4 screenshots](evidence/T4-stop-reap/) |
| T5 Ctrl+C and exit | M3 |1. Start backup, paused backup, and stubborn in menu; press Ctrl+C 2. Test menu Exit, script wait + Ctrl+C, script exit, and script EOF. 3. Check ps and jobs.log|All live/paused jobs receive SIGTERM (+ SIGCONT if paused); stubborn is force-killed with SIGKILL (FORCE_KILL in log); no children remain in ps; SHUTDOWN remaining=0 is logged|All jobs terminated and reaped in every mode; ps showed no remaining processes; jobs.log recorded STOP_REQ, FORCE_KILL, and SHUTDOWN remaining=0|Pass|`docs/evidence/T5-ctrlc-exit` |
| T6a Invalid input and capacity | M4 | Menu mode (`./jobsupervisor`): Entered invalid choices (`abc`, `-1`), unknown job ID (`99`), finished job ID (`1`), and attempted a 5th concurrent job. | Clear rejection messages displayed; 5th job rejected; running jobs remain active and unaffected. | Clear rejection messages printed (`Invalid choice`, `No job with ID 99`, `Job has finished`, `four jobs are already active`); 4 active jobs continued without crashing. | Pass | `docs/evidence/T6a-invalid-input` |
|T6b Invalid input and capacity | M4 | Script mode (`./jobsupervisor --script scratch/test_t6b.jobs`): Ran malformed command (`paws 1`), unknown job ID (`pause 99`), completed job ID (`start report`, `wait 6`, `list`, `stop 1`), and 5 concurrent `start backup` commands followed by `list` and `exit`. | Each invalid command/ID and the 5th concurrent job is rejected with a clear message; `ERROR`/`FAIL` logged; running jobs remain unaffected and terminate cleanly on `exit`. | `paws 1` skipped (`LIne 2: unknown command`, logged `ERROR`); `pause 99` rejected (`No job with ID 99`); `stop 1` rejected (`Job 1 has finished (exit code 3)`); 5th `start backup` rejected (`Cannot start job: four jobs are already active`, logged `FAIL`); jobs 2–5 remained `running` until `SHUTDOWN remaining=0`. | Pass | `docs/evidence/T6a-invalid-input` |
| T7 Log persistence | M4 | Executed Session 1 (`./jobsupervisor --script demo.jobs`), then Session 2 (`./jobsupervisor`) without deleting `jobs.log`. | Session 2 appends timestamped events directly below Session 1 without overwriting `jobs.log`. | Session 2 lines appended cleanly below Session 1; timestamps, job IDs, and PIDs matched terminal output. | Pass | `docs/evidence/T7-log-persistence`|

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
T6a (Invalid Input and Capacity - Menu Mode)
```
2026-12-11 20:42:20  MENU  PAUSE_REQ  job=2 pid=9428
2026-12-11 20:42:20  MENU  PAUSED     job=2 pid=9428
2026-12-11 20:42:23  MENU  START      job=3 pid=9454 workload=backup
2026-12-11 20:42:26  MENU  PAUSE_REQ  job=3 pid=9454
2026-12-11 20:42:26  MENU  PAUSED     job=3 pid=9454
2026-12-11 20:42:30  MENU  START      job=4 pid=9504 workload=backup
2026-12-11 20:42:32  MENU  PAUSE_REQ  job=4 pid=9504
2026-12-11 20:42:32  MENU  PAUSED     job=4 pid=9504
2026-12-11 20:42:45  MENU  FAIL       active job limit reached
2026-12-11 20:44:40  MENU  FAIL       active job limit reached
```

T6b (Invalid Input and Capacity - Script Mode)
```
2026-12-15 10:18:06  CLI   ERROR      line=2 unknown command
2026-12-15 10:18:06  CLI   START      job=1 pid=4339 workload=report
2026-12-15 10:18:10  CLI   EXIT       job=1 pid=4339 code=3
2026-12-15 10:18:12  CLI   START      job=2 pid=4377 workload=backup
2026-12-15 10:18:12  CLI   START      job=3 pid=4378 workload=backup
2026-12-15 10:18:12  CLI   START      job=4 pid=4379 workload=backup
2026-12-15 10:18:12  CLI   START      job=5 pid=4380 workload=backup
2026-12-15 10:18:12  CLI   FAIL       active job limit reached
2026-12-15 10:18:12  CLI   STOP_REQ   job=2 pid=4377
2026-12-15 10:18:12  CLI   STOP_REQ   job=3 pid=4378
2026-12-15 10:18:12  CLI   STOP_REQ   job=4 pid=4379
2026-12-15 10:18:12  CLI   STOP_REQ   job=5 pid=4380
2026-12-15 10:18:12  CLI   KILLED     job=2 pid=4377 signal=15
2026-12-15 10:18:12  CLI   KILLED     job=3 pid=4378 signal=15
2026-12-15 10:18:12  CLI   KILLED     job=4 pid=4379 signal=15
2026-12-15 10:18:12  CLI   KILLED     job=5 pid=4380 signal=15
2026-12-15 10:18:12  CLI   SHUTDOWN   remaining=0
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

T4 (stop and reap)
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
