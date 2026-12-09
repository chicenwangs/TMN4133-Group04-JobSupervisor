# Test results (T1-T7)

Add a row as soon as you run a test. Use separate rows when results differ by mode or case (e.g. T2a menu, T2b script). Save screenshots in `docs/evidence/` named by test ID, and paste the matching `jobs.log` lines under the table. Record failures too, then retest after the fix. M1 compiles this into report §3 and Appendix B.

| Test | Owner | Mode and steps | Expected | Actual | Pass/Fail | Evidence |
|---|---|---|---|---|---|---|
| T1 Build and launch | M1 | | | | | |
| T2 Normal and failed exits | M1 (idle case with M2) | | | | | |
| T3 Pause and resume | M3 | | | | | |
| T4 Stop and reap | M2 | | | | | |
| T5 Ctrl+C and exit | M3 | | | | | |
| T6a Invalid input and capacity | M4 | | | | | |
| T7 Log persistence | M4 | | | | | |

## Log excerpts

<!-- ### T4 (stop and reap)
```
paste the exact jobs.log lines here
```
-->

## Defects found

| Date | Test | Problem | Fix (PR) | Retest result |
|---|---|---|---|---|
