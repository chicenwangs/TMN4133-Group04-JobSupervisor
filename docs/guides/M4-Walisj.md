# Your guide: M4 · Interface & logging (Walisj)

**Your part:** everything the user sees. **Your files:** `src/ui.c`, `src/log.c`, `src/main.c`, `demo.jobs`.
**Your issues:** code #8, #9, #10, #11 · tests #17 (T6), #18 (T7) · other: #20 (submission checklist).
**You review** pull requests from M1 (dygnrbtrsy). **Your reviewer** is M3 (scrlettlove).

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
7. **Using AI?** Open `docs/ai-context/M4.md`, copy the whole file, and paste it as the first message of each new AI chat.
8. **Read** `src/jobs.h` (the contract everyone codes against) and `docs/brief/` (the 8 brief images).

## Step 1 · Logging (issue #10) — start first, checkpoint **Sun 6 Dec**

Everyone calls `log_event()`, so the sooner it's real the better. Branch: `feat/logging`. File: `src/log.c`.

- [ ] Open `jobs.log` in append mode so runs accumulate.
- [ ] One line per event: `2026-12-08 10:30:01  CLI   START     job=1 pid=4120 workload=backup` (leave out `job=`/`pid=` when they're -1).
- [ ] `fflush` after each line. If the file can't be written, print a clear error once and keep running.
- [ ] Pull request `Closes #10` → reviewer: **scrlettlove (M3)**.

## Step 2 · The menu (issue #8) — checkpoint **Sun 6 Dec**

Branch: `feat/menu`. File: `src/ui.c`.

- [ ] Show 1 Start, 2 List, 3 Pause, 4 Resume, 5 Stop, 6 Exit. Before reading input, call `wait_for_event(STDIN_FILENO, -1)` so finished jobs are reaped while the menu waits.
- [ ] Check input carefully (`strtol` plus an end-pointer check). Junk, empty or negative input → clear message.
- [ ] **List:** `JOB  PID  WORKLOAD  STATE  OUTCOME` (outcome = `code N`, `signal N (name)` or `-`).
- [ ] Exit or end of input (Ctrl+D) → return, and `main()` calls `shutdown_all()`.

**Done when:** with M1's code merged, Start → List → Exit works end to end and the log has `START` and `SHUTDOWN` lines.

## Step 3 · Script mode (issue #9) and Ctrl+C (issue #11) — feature freeze **Sun 13 Dec**

Branches: `feat/script`, `feat/sigint`.

- [ ] Script: read the file line by line; skip blank lines and `#` comments; echo each command (`> pause 1`); support `start`, `list`, `pause`, `resume`, `stop`, `wait N`, `exit`; end of file = exit.
- [ ] A bad line → `demo.jobs:7: unknown command 'paws' (skipped)`, log `ERROR`, carry on. Write this rule in the README.
- [ ] `wait N`: keep calling `wait_for_event(-1, remaining)` until N seconds pass or Ctrl+C is pressed.
- [ ] Ctrl+C: the SIGINT handler only sets a flag and calls `wake_main_loop()`. The menu/script loop notices the flag, prints `Ctrl+C received, shutting down...` and returns.
- [ ] Keep `demo.jobs` matching the spec's lifecycle example.

## Step 4 · Your tests (issues #17, #18) — week 4

- [ ] **T6** in both modes: malformed command, unknown job ID (99), a finished job's ID, a 5th concurrent job → clear rejection, other jobs unaffected.
- [ ] **T7:** two sessions → the second appends; match log lines to the terminal.
- [ ] Add the results to `docs/test-results.md`.

## Step 5 · Report and submission (issue #20) — week 4

- [ ] §2: menu and script flow, logging.
- [ ] **§5 GitHub:** repo link, `v1.0` tag or commit ID, contribution table (one row per member with their PRs/commits), a Git history screenshot, one review example.
- [ ] References; final PDF formatting (faculty cover page, contents, numbering, captions, Times New Roman 12).
- [ ] Tag the final version: `git tag v1.0 && git push origin v1.0`.
- [ ] Build `TMN4133SP-Group04-JobSupervisor.zip` and submit it on eLEAP (after M3's clean-folder check).

## Before the practical check, be able to explain
Why the SIGINT handler only sets a flag · how the menu notices Ctrl+C or a finished child while waiting for input · how `wait N` stays responsive · why append mode keeps the log across runs.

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

- **Log AI use as you go** in `docs/ai-log/M4.md` (one row per real use). Don't reconstruct it at the end. Never fake logs, screenshots, commits or test results.
- **Record test results** in `docs/test-results.md` as you run them, and save terminal screenshots in `docs/evidence/`, named by test (e.g. `T4-ps-check.png`).
- Write **your own §4 reflection**: one feature/change/test you did (point to a file, commit or test ID), one technical decision and why, how you checked it and what you learned, and your AI use (or a non-use declaration).
- **Record your segment** of the video: demonstrate your part and explain one process or signal decision.
- **Prepare for the practical check** (no AI, 3-4 minutes): you may be asked about *any* module. Before submission we do a one-hour walkthrough where each person explains their module to the others.

## Where things are

| What | Where |
|---|---|
| The contract | `src/jobs.h` |
| Your AI context file | `docs/ai-context/M4.md` |
| Your AI log | `docs/ai-log/M4.md` |
| Test results | `docs/test-results.md` |
| Team brief images | `docs/brief/` |
| Workflow rules | `docs/WORKFLOW.md` |
