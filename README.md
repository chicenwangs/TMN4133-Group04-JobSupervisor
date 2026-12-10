# JobSupervisor — TMN4133 System Programming, Group 04

**Repository:** https://github.com/chicenwangs/TMN4133-Group04-JobSupervisor

A Linux terminal tool, written in C, that starts small jobs, shows their state, lets you pause, resume or stop them, and cleans up every job it started when it closes. Every job's lifecycle is recorded in `jobs.log`.

> **Status:** skeleton. Every module is a stub that compiles; each member replaces their stubs (see the issues).

## Team

| Role | GitHub | Owns | Files |
|---|---|---|---|
| **M1** Launch | `dygnrbtrsy` | starting the jobs | `src/jobs.c`, `workloads/backup.c`, `workloads/report.c`, `workloads/stubborn.c`, `Makefile` |
| **M2** Child events | `chicenwangs` | noticing when jobs change | `src/events.c` |
| **M3** Control & shutdown | `scrlettlove` | pausing, resuming and stopping jobs | `src/control.c` |
| **M4** Interface & logging | `Walisj` | everything the user sees | `src/ui.c`, `src/log.c`, `src/main.c`, `demo.jobs` |

## Build

Requires Linux, GCC and make.

```bash
make            # builds ./jobsupervisor and the workloads in ./workloads/
make clean
```

Equivalent compiler command: `gcc -Wall -Wextra -g -o jobsupervisor src/*.c` (plus one `gcc` per workload). It must build with **no warnings**; GitHub Actions also builds every pull request with `-Werror`.

## Run

Run from the repository root (the workloads are started from `./workloads/`).

```bash
./jobsupervisor                       # interactive menu
./jobsupervisor --script demo.jobs    # run commands from a file
```

### Script syntax

Commands,are read  one per line (`#` starts a comment, blank lines are ignored and reaching EOF exits cleanly). Each valid command line is echoed before it runs):

| Command | Effect |
|---|---|
| `start <workload>` | start `backup` or `report` (or `stubborn`, the test workload for the SIGKILL fallback) |
| `list` | show job ID, PID, workload, state and outcome |
| `pause <id>` / `resume <id>` / `stop <id>` | send SIGSTOP / SIGCONT / SIGTERM to that job |
| `wait <seconds>` | wait while still collecting child events |
| `exit` | clean up and end (end of file does the same) |

Invalid lines or bad arguements are reported with their line number, skipped withour stopping the script and logged ad 'ERROR' in 'jobs.log'.
### Workloads

`backup` and `report` are the two documented workloads. Each prints one line
when it starts and one when it finishes.

| Workload | Approximate runtime | Exit code on completion |
| --- | --- | --- |
| `backup` | 10 seconds | `0` |
| `report` | 3 seconds | `3` |

`stubborn` is a test helper used only for the T5 SIGKILL fallback demo.
It ignores SIGTERM and exits with `0` after about 30 seconds if allowed
to finish normally.

### Log file

Events are appended to `jobs.log` in the current directory, so run from the repository root. Each run adds to the file; it is never overwritten.

## Known limitations

_To be completed by M3 before submission (same points as report §7)._

## For the team

- Your step-by-step guide: [`docs/guides/`](docs/guides/)
- AI context to paste into your AI chat: [`docs/ai-context/`](docs/ai-context/)
- How we use GitHub: [`docs/WORKFLOW.md`](docs/WORKFLOW.md)
- Try your module on its own: put a test `main()` in `scratch/try_x.c` and run `make scratch/try_x` (`scratch/` is not committed)
- Test results: [`docs/test-results.md`](docs/test-results.md) · AI disclosure logs: [`docs/ai-log/`](docs/ai-log/)
- Team brief (8 images): [`docs/brief/`](docs/brief/)
