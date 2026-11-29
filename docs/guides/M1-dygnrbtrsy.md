# Your guide: M1 · Launch (dygnrbtrsy)

**Your part:** starting the jobs. **Your files:** `src/jobs.c`, `workloads/backup.c`, `workloads/report.c`, `workloads/stubborn.c`, `Makefile`.
**Your issues:** code #2, #3 · tests #12 (T1), #13 (T2).
**You review** pull requests from M2 (chicenwangs). **Your reviewer** is M4 (Walisj).

Read the whole guide once, then work through it in order. Tick the boxes as you go.

## Key dates

| Date | Milestone |
|---|---|
| Sun 29 Nov | Week 1 ends: repo ready, everyone has accepted the invite and built the skeleton |
| **Wed 2 Dec** | M1's job table and `start_job()` merged (everyone else builds on it) |
| **Sun 6 Dec** | **Checkpoint:** one job works end to end from the menu: start, run, exit, reaped, logged |
| **Sun 13 Dec** | **Feature freeze:** every feature merged to `main`; only bug fixes after this |
| 14-19 Dec | Tests T1-T7, report, video |
| **Sat 19 Dec** | Everything ready (internal target) |
| Sun 20 Dec | Submit (one day of buffer) |
| Mon 21 Dec | Official deadline (time is on eLEAP) |

## Step 0 · Set up (once, about 20 minutes)

1. **Accept the invite.** Check your email, or open https://github.com/chicenwangs/TMN4133-Group04-JobSupervisor/invitations while logged in to GitHub. Invites expire after 7 days, so do it today.
2. **Get a Linux terminal:** Ubuntu in a VM, WSL2, or a Linux machine. Install the tools:
   ```bash
   sudo apt update && sudo apt install -y build-essential git gh procps
   gcc --version
   ```
3. **Tell git who you are.** Use the email on your GitHub account, or commits won't count as yours:
   ```bash
   git config --global user.name  "Your Name"
   git config --global user.email "the-email-on-your-github-account@example.com"
   ```
4. **Log in and clone:**
   ```bash
   gh auth login                     # GitHub.com → HTTPS → login with a web browser
   gh repo clone chicenwangs/TMN4133-Group04-JobSupervisor
   cd TMN4133-Group04-JobSupervisor
   ```
5. **Build and run the skeleton:**
   ```bash
   make
   ./jobsupervisor
   ```
   You should see `[stub] menu not implemented yet` and no compiler warnings. Every module starts as a stub, so the program builds before anyone has finished.
6. **Assign yourself your issues** (listed at the top of this guide): open each one on GitHub → **Assignees** → *assign yourself*.
7. **Using AI?** Open `docs/ai-context/M1.md`, copy the whole file, and paste it as the first message of each new AI chat.
8. **Read** `src/jobs.h` (the contract everyone codes against) and `docs/brief/` (the 8 brief images).

## Step 1 · Job table and `start_job()` (issue #2) — merge by **Wed 2 Dec**

Everyone else plugs into this, so it comes first. Branch: `feat/job-table`.

- [ ] In `src/jobs.c`, keep a `static` array of `job_t` records, a count, and the next job ID (starts at 1).
- [ ] Implement `find_job`, `find_job_by_pid`, `job_count`, `job_at`, `active_job_count` (running + paused).
- [ ] `start_job(name)`: reject unknown names, a 5th active job and starting during shutdown, each with a clear message and a `FAIL` log line.
- [ ] `fork()`. If it fails: `perror`, log, return -1, and don't register anything.
- [ ] In the child: `setpgid(0, 0)`, then `execl("./workloads/<name>", ...)`. If exec returns: print the error to stderr and call `_exit(127)`.
- [ ] In the parent: add the record (id, pid, name, running), log `START`, print `Started job N (pid P)`, return the id.
- [ ] `make` with no warnings → pull request `Closes #2` → reviewer: **Walisj (M4)**.

**Done when:** after M4's menu is merged, Start shows a job ID and PID, and `list` shows it as running.

## Step 2 · The workloads (issue #3) — `backup` by **Sun 6 Dec**, all three by **Sun 13 Dec**

Branch: `feat/workloads`. Keep them short, predictable, and quiet (one line at start, one at the end).

- [ ] `backup`: runs about 10 s (e.g. 10 × `sleep(1)`), exits 0. Long enough to pause and resume.
- [ ] `report`: runs about 3 s, exits with a fixed non-zero code (e.g. 3).
- [ ] `stubborn`: ignores SIGTERM (`signal(SIGTERM, SIG_IGN)`), runs about 30 s. Only for the SIGKILL fallback demo.
- [ ] Write their durations and exit codes in the README.

## Step 3 · Your tests (issues #12, #13) — week 4

- [ ] **T1:** `make` (capture the command, the clean result and `gcc --version`). Start `backup` and `report` → different job IDs and PIDs.
- [ ] **T2:** `backup` exits 0; `report` exits with its code. Exec failure: `mv workloads/report workloads/report.bak`, `start report` → recorded as exit code 127 and the supervisor still works; then move it back.
- [ ] Add each result to `docs/test-results.md` with screenshots and matching `jobs.log` lines.

## Step 4 · Report and admin — week 4

- [ ] §1 Introduction (scenario, objectives, scope, Linux and GCC version, the workloads, LU3/LU4).
- [ ] §2 fork/exec part + the **parent-child diagram**.
- [ ] README: build steps and workloads (M4 gives you the script syntax).
- [ ] **§3 test table + Appendix B:** collect everyone's rows from `docs/test-results.md`.
- [ ] Do the final clean run that produces the `jobs.log` we submit.

## Before the practical check, be able to explain
`fork()` return values · what `exec` replaces · why `_exit(127)` · why `setpgid(0, 0)` · how a failed exec shows up in `list` and the log.

## The git cycle (every task, every time)

```bash
git switch main
git pull                              # get everyone's latest work
git switch -c feat/short-name         # e.g. feat/job-table, feat/sigchld
# ... edit your files ...
make                                  # must build with no warnings
./jobsupervisor                       # try it
git add src/your-file.c
git commit -m "Add job table and start_job()"   # say what changed, not "update"
git push -u origin feat/short-name
```

Then on GitHub: **Compare & pull request** → the template opens. Write `Closes #N`, say how you tested it, tick the AI-use box, and choose your reviewer on the right. Wait for the green **build** check and an approval, then **Merge pull request** (keep the default "Create a merge commit"). Finally:

```bash
git switch main && git pull           # your merged work is now on main
git branch -d feat/short-name
```

**Someone else merged while you were working?** `git switch feat/short-name && git merge main`, fix any conflicts, `make`, then push again.

**Reviewing someone's pull request:** open it → **Files changed** → read it, and ask about anything you don't understand. Try it locally with `gh pr checkout <number>` and `make`. Then **Review changes** → *Approve* or *Request changes*. Reviews count as evidence for the GitHub marks.

## Everyone, all project long

- **Log AI use as you go** in `docs/ai-log/M1.md` (one row per real use). Don't reconstruct it at the end. Never fake logs, screenshots, commits or test results.
- **Record test results** in `docs/test-results.md` as you run them, and save terminal screenshots in `docs/evidence/`, named by test (e.g. `T4-ps-check.png`).
- Write **your own §4 reflection**: one feature/change/test you did (point to a file, commit or test ID), one technical decision and why, how you checked it and what you learned, and your AI use (or a non-use declaration).
- **Record your segment** of the video: demonstrate your part and explain one process or signal decision.
- **Prepare for the practical check** (no AI, 3-4 minutes): you may be asked about *any* module. Before submission we do a one-hour walkthrough where each person explains their module to the others.

## Where things are

| What | Where |
|---|---|
| The contract | `src/jobs.h` |
| Your AI context file | `docs/ai-context/M1.md` |
| Your AI log | `docs/ai-log/M1.md` |
| Test results | `docs/test-results.md` |
| Team brief images | `docs/brief/` |
| Workflow rules | `docs/WORKFLOW.md` |
