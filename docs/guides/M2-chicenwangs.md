# Your guide: M2 · Child events (chicenwangs)

**Your part:** noticing when jobs change. **Your files:** `src/events.c`.
**Your issues:** code #4, #5 · tests #15 (T4) · other: #19 (add the lecturer).
**You review** pull requests from M3 (scrlettlove). **Your reviewer** is M1 (dygnrbtrsy).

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

1. **You own the repo, so there's no invite to accept.** Check that the other three have joined: repo **Settings → Collaborators**. Invites expire after 7 days; re-send any that do.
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
7. **Using AI?** Open `docs/ai-context/M2.md`, copy the whole file, and paste it as the first message of each new AI chat.
8. **Read** `src/jobs.h` (the contract everyone codes against) and `docs/brief/` (the 8 brief images).

## Step 1 · SIGCHLD and `drain_children()` (issue #4) — checkpoint **Sun 6 Dec**

Branch: `feat/sigchld`. All in `src/events.c`.

- [ ] `events_init()`: create the self-pipe; make both ends non-blocking and close-on-exec; install the SIGCHLD handler with `sigaction()` (`SA_RESTART`, not `SA_NOCLDSTOP`).
- [ ] The handler only calls `wake_main_loop()`, which writes one byte to the pipe (saving and restoring `errno`).
- [ ] `drain_children()`: loop `waitpid(-1, &status, WNOHANG | WUNTRACED | WCONTINUED)` until it returns 0 or -1/`ECHILD`. Update the job via `find_job_by_pid()`: exited (code), killed (signal), paused, resumed. Log `EXIT`, `KILLED`, `PAUSED`, `RESUMED`.
- [ ] `make` with no warnings → pull request `Closes #4` → reviewer: **dygnrbtrsy (M1)**.

**Done when:** a job that finishes shows `exited, code 0` in `list` and an `EXIT` line in the log, and `ps` shows no zombie.

## Step 2 · Reap while the menu is idle (issue #5) — feature freeze **Sun 13 Dec**

Branch: `feat/idle-wakeup`.

- [ ] `wait_for_event(fd, timeout_ms)`: `poll()` the pipe and `fd`; return as soon as anything happens; treat `EINTR` as a wake-up.
- [ ] On every wake: empty the pipe, call `drain_children()`, return 1 if `fd` is readable (or at EOF), otherwise 0.
- [ ] Tell M3 and M4 when it's merged: M3's shutdown wait and M4's menu and `wait N` depend on it.

**Done when:** start `report`, don't touch the keyboard, and within a second of it finishing the log has its `EXIT` line and `ps` shows no `Z`.

## Step 3 · Your tests (issue #15) — week 4

- [ ] **T4:** stop a running job, then a paused one. From a second terminal, while the supervisor is still running: `ps -o pid,ppid,stat,cmd -p <PID>` → no zombie. Screenshot both terminals plus the log lines.
- [ ] **Idle reaping:** short job ends while the menu waits → no zombie, `EXIT` logged.
- [ ] Add the results to `docs/test-results.md`.

## Step 4 · Report, video and admin — week 4

- [ ] §2: `waitpid()` status handling, signal handling while idle, the **job state diagram**.
- [ ] §6 presentation summary (link, each member's segment and timestamp).
- [ ] Edit the video; create `presentation_link.txt`.
- [ ] **Repo owner jobs:** help teammates who can't accept the invite, and add the lecturer as a collaborator once you have their username (issue #19: Settings → Collaborators → Add people).

## Before the practical check, be able to explain
Why the handler doesn't call `waitpid()` or `printf()` · why one SIGCHLD can mean several children · `WNOHANG`/`WUNTRACED`/`WCONTINUED` · what a zombie is and how `ps` shows it · how the idle menu wakes up.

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

- **Log AI use as you go** in `docs/ai-log/M2.md` (one row per real use). Don't reconstruct it at the end. Never fake logs, screenshots, commits or test results.
- **Record test results** in `docs/test-results.md` as you run them, and save terminal screenshots in `docs/evidence/`, named by test (e.g. `T4-ps-check.png`).
- Write **your own §4 reflection**: one feature/change/test you did (point to a file, commit or test ID), one technical decision and why, how you checked it and what you learned, and your AI use (or a non-use declaration).
- **Record your segment** of the video: demonstrate your part and explain one process or signal decision.
- **Prepare for the practical check** (no AI, 3-4 minutes): you may be asked about *any* module. Before submission we do a one-hour walkthrough where each person explains their module to the others.

## Where things are

| What | Where |
|---|---|
| The contract | `src/jobs.h` |
| Your AI context file | `docs/ai-context/M2.md` |
| Your AI log | `docs/ai-log/M2.md` |
| Test results | `docs/test-results.md` |
| Team brief images | `docs/brief/` |
| Workflow rules | `docs/WORKFLOW.md` |
