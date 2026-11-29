# Your guide: M2 · Child events (chicenwangs)

**Your part:** noticing when jobs change. **Your files:** `src/events.c`.
**Your issues:** code #4, #5 · tests #15 (T4) · other: #19 (add the lecturer).
**You review** pull requests from M3 (scrlettlove). **Your reviewer** is M1 (dygnrbtrsy).

Read the whole guide once, then work through it in order. The checklists match the boxes in your GitHub issues, so tick them there as you finish. If a term is new to you, see `docs/brief/` or ask your AI using your context file.

## Your work at a glance

| Step | What | Issue | Due |
|---|---|---|---|
| 0 | Set up, check the invites | — | Mon 30 Nov |
| 1 | SIGCHLD handler and `drain_children()` | #4 | **Sun 6 Dec** |
| 2 | Reap while idle: `wait_for_event()` | #5 | Sun 13 Dec |
| 3 | Test T4 + idle reaping | #15 | Sat 19 Dec |
| 4 | Report §2 part, §6, video, lecturer invite | #19 | Sat 19 Dec |

**Your tasks live on GitHub as issues.** Each issue is one task; its label (`M2`) says it's yours, and its milestone is the due date. Issue #1 is for all four of us. [Open your issue list](https://github.com/chicenwangs/TMN4133-Group04-JobSupervisor/issues?q=is%3Aissue+label%3AM2).

## Key dates

| Date | Milestone |
|---|---|
| **Mon 30 Nov** | Invite accepted, repo cloned, skeleton built (Step 0) |
| **Wed 2 Dec** | M1's job table and `start_job()` merged (everyone else builds on it) |
| **Sun 6 Dec** | **Checkpoint:** one job works end to end from the menu: start, run, exit, reaped, logged |
| **Sun 13 Dec** | **Feature freeze:** every feature merged to `main`; only bug fixes after this |
| 14-19 Dec | Tests T1-T7, report, video |
| **Thu 17 Dec** | Walkthrough: each of us explains our module to the others (practical-check prep) |
| **Sat 19 Dec** | Everything ready (internal target) |
| Sun 20 Dec | Submit (one day of buffer) |
| Mon 21 Dec | Official deadline (time is on eLEAP) |

## Step 0 · Set up (once, about 20 minutes)

1. **You own the repo, so there's no invite to accept.** Check that the other three have joined: repo **Settings → Collaborators**. Invites expire after 7 days; re-send any that do.
2. **Get a Linux terminal:** Ubuntu in a VM, WSL2, or a Linux machine. On Windows, open PowerShell as administrator, run `wsl --install`, restart, then open **Ubuntu** from the Start menu. Install the tools:
   ```bash
   sudo apt update && sudo apt install -y build-essential git gh procps
   gcc --version
   ```
   If `gh` is "not found" (older Ubuntu), follow [GitHub CLI's Linux install guide](https://github.com/cli/cli/blob/trunk/docs/install_linux.md).
3. **Tell git who you are.** Use your GitHub **noreply** address so your commits are linked to your account and never rejected for exposing a private email. Find it on GitHub: profile picture → **Settings → Emails**; it looks like `12345678+username@users.noreply.github.com`.
   ```bash
   git config --global user.name  "Your Name"
   git config --global user.email "12345678+username@users.noreply.github.com"
   ```
4. **Log in and clone.** For `gh auth login` choose: GitHub.com → HTTPS → **Yes** (authenticate Git) → Login with a web browser.
   ```bash
   gh auth login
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
8. **Read** `src/jobs.h` (the contract everyone codes against) and `docs/brief/` (the 8 brief images). Then tick your box on **issue #1**, or comment there if you want something in `jobs.h` changed, by **Wed 2 Dec**. Where the brief images and this guide differ, this guide wins.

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

Then on GitHub: **Compare & pull request** → the template opens. Write `Closes #N`, say how you tested it, tick the AI-use box, and choose your reviewer under **Reviewers** on the right. Wait for the green **build** check and an approval, then **you** click **Merge pull request** (keep the default "Create a merge commit"). GitHub doesn't enforce these rules on our free plan, so they only work if we all stick to them. Finally:

```bash
git switch main && git pull           # your merged work is now on main
git branch -d feat/short-name
```

**Someone else merged while you were working?** Bring their work into your branch:

```bash
git switch feat/short-name
git fetch origin
git merge origin/main                 # fix any conflicts, then:
make && git push
```

**Reviewing someone's pull request:** open it → **Files changed** → read it, and ask about anything you don't understand. Try it locally with `gh pr checkout <number>` and `make`. Then **Review changes** → *Approve* or *Request changes*. Reviews count as evidence for the GitHub marks.

## Test your part on its own

You don't have to wait for the others to check your work. Create the folder once with `mkdir -p scratch` (it isn't in the repo). Put a small test program with its own `main()` in it and build it with `make scratch/<name>`: the Makefile links it with every module except `main.c`. Everything in `scratch/` is ignored by git, so it never gets committed.

Until M1's job table is merged (Wed 2 Dec), `find_job_by_pid()` returns NULL for every child, so test the signal handling with your own children:

1. Create `scratch/try_events.c`: call `events_init()`, `fork()` three children that `sleep(1)` and then `_exit()` with codes 0, 1 and 2, then loop a few times calling `sleep(1)` and `drain_children()`. For Step 2, call `wait_for_event(-1, 1000)` in the loop instead.
2. While testing, let `drain_children()` print every PID and status it collects, even unknown ones. Remove that debug print before your pull request.
3. Build and run: `make scratch/try_events && ./scratch/try_events`. In a second terminal, `ps -o pid,stat,cmd --ppid <driver PID>` should show no `Z` once they are reaped.
4. After Wed 2 Dec, use `start_job()` instead of your own `fork()`, and check that the job records change.

## Step 1 · SIGCHLD and `drain_children()` (issue #4) — checkpoint **Sun 6 Dec**

Branch: `feat/sigchld`. All in `src/events.c`.

- [ ] `events_init()`: create the self-pipe; make both ends non-blocking and close-on-exec; install the SIGCHLD handler with `sigaction()` (`SA_RESTART`, not `SA_NOCLDSTOP`).
- [ ] The handler only calls `wake_main_loop()`, which writes one byte to the pipe (saving and restoring `errno`).
- [ ] `drain_children()`: loop `waitpid(-1, &status, WNOHANG | WUNTRACED | WCONTINUED)` until it returns 0 or -1/`ECHILD`. Update the job via `find_job_by_pid()`: exited (code), killed (signal), paused, resumed. Log `EXIT`, `KILLED`, `PAUSED`, `RESUMED`.
- [ ] `make` with no warnings → pull request `Closes #4` → reviewer: **dygnrbtrsy (M1)**.

**Done when:** your `scratch/try_events` children are all reaped (no `Z` in `ps`) with the right exit codes. After merging with M1 and M4, a finished job shows `exited, code 0` in `list` and an `EXIT` line in the log.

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
- [ ] **Run the video** (up to **20 minutes**). Agree the running order, collect each person's segment, edit, and create `presentation_link.txt` with a link the lecturer can open. The spec requires it to show:
  - [ ] each member demonstrating their part and explaining one process or signal decision
  - [ ] a menu run, and a reproducible CLI run (`--script`) that includes pause and resume
  - [ ] a child exiting, with reaping evidence (`ps` shows no zombie)
  - [ ] Ctrl+C cleanup with live jobs
  - [ ] one AI suggestion that was verified or rejected (or a manual verification decision)
- [ ] **Repo owner jobs:** help teammates who can't accept the invite, and add the lecturer as a collaborator once you have their username (issue #19: Settings → Collaborators → Add people).

## Before the practical check, be able to explain
Why the handler doesn't call `waitpid()` or `printf()` · why one SIGCHLD can mean several children · `WNOHANG`/`WUNTRACED`/`WCONTINUED` · what a zombie is and how `ps` shows it · how the idle menu wakes up.

## Everyone, all project long

- **Stuck?** Ask in the WhatsApp group or comment on your GitHub issue. If someone else's part blocks you for more than a day, say so straight away.
- **The report** is written in our shared report document (we agree where at the first meeting), not in the repo. Put your sections there.
- **Log AI use as you go** in `docs/ai-log/M2.md` (one row per real use). Don't reconstruct it at the end. Never fake logs, screenshots, commits or test results.
- **Record test results** in `docs/test-results.md` as you run them, and save terminal screenshots in `docs/evidence/`, named by test (e.g. `T4-ps-check.png`).
- Write **your own §4 reflection**: one feature/change/test you did (point to a file, commit or test ID), one technical decision and why, how you checked it and what you learned, and your AI use (or a non-use declaration).
- **Record your segment** of the video: demonstrate your part and explain one process or signal decision.
- **Prepare for the practical check** (no AI, 3-4 minutes): you may be asked about *any* module. On **Thu 17 Dec** we do a one-hour walkthrough where each person explains their module to the others.

## Where things are

| What | Where |
|---|---|
| The contract | `src/jobs.h` |
| Your AI context file | `docs/ai-context/M2.md` |
| Your AI log | `docs/ai-log/M2.md` |
| Test results | `docs/test-results.md` |
| Team brief images | `docs/brief/` |
| Workflow rules | `docs/WORKFLOW.md` |
