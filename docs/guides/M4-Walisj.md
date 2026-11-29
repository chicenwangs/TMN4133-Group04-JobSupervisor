# Your guide: M4 · Interface & logging (Walisj)

**Your part:** everything the user sees. **Your files:** `src/ui.c`, `src/log.c`, `src/main.c`, `demo.jobs`.
**Your issues:** code #8, #9, #10, #11 · tests #17 (T6), #18 (T7) · other: #20 (submission checklist).
**You review** pull requests from M1 (dygnrbtrsy). **Your reviewer** is M3 (scrlettlove).

Read the whole guide once, then work through it in order. The checklists match the boxes in your GitHub issues, so tick them there as you finish. If a term is new to you, see `docs/brief/` or ask your AI using your context file.

## Your work at a glance

| Step | What | Issue | Due |
|---|---|---|---|
| 0 | Set up | — | Mon 30 Nov |
| 1 | Logging to `jobs.log` (start first) | #10 | **Sun 6 Dec** |
| 2 | Menu | #8 | **Sun 6 Dec** |
| 3 | Script mode and Ctrl+C | #9, #11 | Sun 13 Dec |
| 4 | Tests T6, T7 | #17, #18 | Sat 19 Dec |
| 5 | Report §2 part, §5, PDF, submission | #20 | Sun 20 Dec |

**Your tasks live on GitHub as issues.** Each issue is one task; its label (`M4`) says it's yours, and its milestone is the due date. Issue #1 is for all four of us. [Open your issue list](https://github.com/chicenwangs/TMN4133-Group04-JobSupervisor/issues?q=is%3Aissue+label%3AM4).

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

1. **Accept the invite.** Check your email, or open [your invitation page](https://github.com/chicenwangs/TMN4133-Group04-JobSupervisor/invitations) while logged in to GitHub. Invites expire after 7 days, so do it today.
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
7. **Using AI?** Open `docs/ai-context/M4.md`, copy the whole file, and paste it as the first message of each new AI chat.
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

Logging and the menu run inside the real program, so you can test most of it directly:

1. Logging: `scratch/try_log.c` calls `log_set_mode("CLI")` and `log_event()` a few times (with and without job/pid), then run `cat jobs.log`. Run it twice: the second run must **add** lines, not replace them. To test the error message, `chmod -w jobs.log`, run it, then `chmod +w jobs.log`.
2. Menu: `make && ./jobsupervisor`. Until M1's part is merged, Start prints a stub message; that's expected. Try junk input: letters, an empty line, `-1`, `99`.
3. Piped input must work too, because tests and the video can use it: `printf '2\n6\n' | ./jobsupervisor` should list the jobs and exit cleanly.

## Step 1 · Logging (issue #10) — start first, checkpoint **Sun 6 Dec**

Everyone calls `log_event()`, so the sooner it's real the better. Branch: `feat/logging`. File: `src/log.c`.

- [ ] Open `jobs.log` in append mode so runs accumulate.
- [ ] One line per event: `2026-12-08 10:30:01  CLI   START     job=1 pid=4120 workload=backup` (leave out `job=`/`pid=` when they're -1).
- [ ] `fflush` after each line. If the file can't be written, print a clear error once and keep running.
- [ ] Pull request `Closes #10` → reviewer: **scrlettlove (M3)**.

## Step 2 · The menu (issue #8) — checkpoint **Sun 6 Dec**

Branch: `feat/menu`. File: `src/ui.c`.

- [ ] Show 1 Start, 2 List, 3 Pause, 4 Resume, 5 Stop, 6 Exit. Before reading input, call `wait_for_event(STDIN_FILENO, -1)` so finished jobs are reaped while the menu waits.
- [ ] Call `setvbuf(stdin, NULL, _IONBF, 0)` once at the start. `poll()` can't see input that `fgets()` has already buffered, so without this, pasted or piped input can make the menu hang.
- [ ] Check input carefully (`strtol` plus an end-pointer check). Junk, empty or negative input → clear message.
- [ ] **List:** `JOB  PID  WORKLOAD  STATE  OUTCOME` (outcome = `code N`, `signal N (name)` or `-`).
- [ ] Exit or end of input (Ctrl+D) → return, and `main()` calls `shutdown_all()`.

**Done when:** with M1's code merged, Start → List → Exit works end to end and the log has `START` and `SHUTDOWN` lines.

## Step 3 · Script mode (issue #9) and Ctrl+C (issue #11) — feature freeze **Sun 13 Dec**

Branches: `feat/script`, `feat/sigint`.

- [ ] Script: read the file line by line; skip blank lines and `#` comments; echo each command (`> pause 1`); support `start`, `list`, `pause`, `resume`, `stop`, `wait N`, `exit`; end of file = exit.
- [ ] A bad line → `demo.jobs:7: unknown command 'paws' (skipped)`, log `ERROR`, carry on.
- [ ] Fill in the README's **Script syntax** section, including the rule for bad lines.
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
- [ ] Collect everyone's name and matric number for the faculty cover page (with the course code, project title, group number and submission date).
- [ ] References; final PDF formatting (faculty cover page, contents, numbering, captions, Times New Roman 12).
- [ ] Tag the final version: `git tag v1.0 && git push origin v1.0`.
- [ ] Build `TMN4133SP-Group04-JobSupervisor.zip` and submit it on eLEAP (after M3's clean-folder check).

## Before the practical check, be able to explain
Why the SIGINT handler only sets a flag · how the menu notices Ctrl+C or a finished child while waiting for input · how `wait N` stays responsive · why append mode keeps the log across runs.

## Everyone, all project long

- **Stuck?** Ask in the WhatsApp group or comment on your GitHub issue. If someone else's part blocks you for more than a day, say so straight away.
- **The report** is written in our shared report document (we agree where at the first meeting), not in the repo. Put your sections there.
- **Log AI use as you go** in `docs/ai-log/M4.md` (one row per real use). Don't reconstruct it at the end. Never fake logs, screenshots, commits or test results.
- **Record test results** in `docs/test-results.md` as you run them, and save terminal screenshots in `docs/evidence/`, named by test (e.g. `T4-ps-check.png`).
- Write **your own §4 reflection**: one feature/change/test you did (point to a file, commit or test ID), one technical decision and why, how you checked it and what you learned, and your AI use (or a non-use declaration).
- **Record your segment** of the video: demonstrate your part and explain one process or signal decision.
- **Prepare for the practical check** (no AI, 3-4 minutes): you may be asked about *any* module. On **Thu 17 Dec** we do a one-hour walkthrough where each person explains their module to the others.

## Where things are

| What | Where |
|---|---|
| The contract | `src/jobs.h` |
| Your AI context file | `docs/ai-context/M4.md` |
| Your AI log | `docs/ai-log/M4.md` |
| Test results | `docs/test-results.md` |
| Team brief images | `docs/brief/` |
| Workflow rules | `docs/WORKFLOW.md` |
