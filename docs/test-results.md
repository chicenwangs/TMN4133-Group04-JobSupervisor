# Test results (T1-T7)

Add a row as soon as you run a test. Use separate rows when results differ by mode or case (e.g. T2a menu, T2b script). Save screenshots in `docs/evidence/` named by test ID, and paste the matching `jobs.log` lines under the table. Record failures too, then retest after the fix. M1 compiles this into report §3 and Appendix B.

| Test | Owner | Mode and steps | Expected | Actual | Pass/Fail | Evidence |
|---|---|---|---|---|---|---|
| T1 Build and launch | M1 | | | | | |
| T2 Normal and failed exits | M1 (idle case with M2) | | | | | |
| T3 Pause and resume | M3 | | | | | |
| T4 Stop and reap | M2 | | | | | |
| T5 Ctrl+C and exit | M3 | | | | | |
T6a Invalid input and capacity | M4 | Menu mode (\`./jobsupervisor\`): Entered invalid choices (\`abc\`, \`-1\`), unknown job ID (\`99\`), finished job ID (\`1\`), and attempted a 5th concurrent job. | Clear rejection messages displayed; 5th job rejected; running jobs remain active and unaffected. | Clear rejection messages printed (\`Invalid choice\`, \`No job with ID 99\`, \`Job has finished\`, \`four jobs are already active\`); 4 active jobs continued without crashing. | PASS | \`docs/evidence/T6a-invalid-input\` |
| T7 Log persistence | M4 | Executed Session 1 (\`./jobsupervisor --script demo.jobs\`), then Session 2 (\`./jobsupervisor\`) without deleting \`jobs.log\`. | Session 2 appends timestamped events directly below Session 1 without overwriting \`jobs.log\`. | Session 2 lines appended cleanly below Session 1; timestamps, job IDs, and PIDs matched terminal output. | PASS | \`docs/evidence/T7-log-persistence\`|

## Log excerpts

<!-- ### T7 (Log persistence)
```text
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

## Defects found

| Date | Test | Problem | Fix (PR) | Retest result |
|---|---|---|---|---|
