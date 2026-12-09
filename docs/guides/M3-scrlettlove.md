# Your guide: M3 · Control & shutdown (scrlettlove)

**Your part:** pausing, resuming and stopping jobs. **Your files:** `src/control.c`.
**Your issues:** code #6, #7 · tests #14 (T3), #16 (T5).
**You review** pull requests from M4 (Walisj). **Your reviewer** is M2 (chicenwangs).

Read the whole guide once, then work through it in order. The checklists match the boxes in your GitHub issues, so tick them there as you finish. If a term is new to you, see `docs/brief/` or ask your AI using your context file.

## Your work at a glance

| Step | What | Issue | Due |
|---|---|---|---|
| 0 | Set up | — | Mon 30 Nov |
| 1 | Pause, resume, stop | #6 | **Sun 6 Dec** |
| 2 | Shutdown with SIGKILL fallback | #7 | Sun 13 Dec |
| 3 | Tests T3, T5 | #14, #16 | Sat 19 Dec |
| 4 | Report §2 part, §4 summary, §7, final check | — | Sat 19 Dec |

**Your tasks live on GitHub as issues.** Each issue is one task; its label (`M3`) says it's yours, and its milestone is the due date. Issue #1 is for all four of us. [Open your issue list](https://github.com/chicenwangs/TMN4133-Group04-JobSupervisor/issues?q=is%3Aissue+label%3AM3).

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
   ```
   If `gh` is "not found" (older Ubuntu), follow [GitHub CLI's Linux install guide](https://github.com/cli/cli/blob/trunk/docs/install_linux.md).
   ```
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
   ```
   You should see `[stub] menu not implemented yet` and no compiler warnings. Every module starts as a stub, so the program builds before anyone has finished.
   ```
6. **Assign yourself your issues** (listed at the top of this guide): open each one on GitHub → **Assignees** → *assign yourself*.
7. **Using AI?** Open `docs/ai-context/M3.md`, copy the whole file, and paste it as the first message of each new AI chat.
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

Your functions need real jobs, so start testing once M1's job table is merged (Wed 2 Dec):

1. Create `scratch/try_control.c`: call `events_init()`, start a `backup`, then `pause_job(id)`, `sleep(2)`, `resume_job(id)`, `sleep(2)`, `stop_job(id)`. Also try invalid moves: pause twice, an unknown ID.
2. Build and run: `make && make scratch/try_control && ./scratch/try_control`. In a second terminal, watch the job: `ps -o pid,stat,cmd -p <job PID>`. STAT shows `T` while it is paused and `S` after resume, and the process is gone after stop (it shows `Z` until M2's reaping is merged).
3. The job table only changes to paused/running/killed once M2's `drain_children()` is merged. Until then, `ps` is your proof that the signals worked.
4. Shutdown (Step 2): start a `backup` and a `stubborn`, call `shutdown_all()`, then check with `ps` that both are gone and that the log has `FORCE_KILL` for `stubborn`. This needs M2's `wait_for_event()` (#5).

## Step 1 · Pause, resume, stop (issue #6) — checkpoint **Sun 6 Dec**

Branch: `feat/job-control`. All in `src/control.c`.

- [ ] Look up the job with `find_job(id)`. Unknown ID → clear message. Only signal live jobs from the table with `pid > 0`. **Never** `kill(0, ...)` **or** `kill(-1, ...)`**.**
- [ ] Pause: only a running job → `SIGSTOP`. Resume: only a paused job → `SIGCONT`. Stop: any live job → `SIGTERM`, plus `SIGCONT` if it was paused (the log then shows `RESUMED` just before `KILLED`; that's expected).
- [ ] Log the request (`PAUSE_REQ`, `RESUME_REQ`, `STOP_REQ`). **Don't change the state yourself**: M2's `drain_children()` does that when `waitpid()` confirms it.
- [ ] Reject invalid moves clearly (`Job 1 is already paused`, `Job 2 has finished`).
- [ ] Check what `kill()` returns; if it fails (e.g. `ESRCH`), call `drain_children()` and report it. A job that ends by itself just as you stop it is fine: the table will show it as exited, which is what really happened.
- [ ] `make` with no warnings → pull request `Closes #6` → reviewer: **chicenwangs (M2)**.

**Done when:** `ps` shows `T` after pause and `S` after resume in your `scratch/try_control` run, and invalid moves are rejected. After merging with M2 and M4: pause job 1, wait a second, `list` shows it paused; resume, and it shows running again.

## Step 2 · Shutdown (issue #7) — feature freeze **Sun 13 Dec**

Branch: `feat/shutdown`.

- [ ] `shutdown_all()` runs only once and sets the flag that makes `start_job()` refuse new jobs.
- [ ] Send `SIGTERM` to every live job (+ `SIGCONT` to paused ones).
- [ ] Wait up to 3 seconds (`GRACE_PERIOD_MS`), calling `wait_for_event(-1, remaining)` until no live jobs remain.
- [ ] `SIGKILL` anything still alive and log `FORCE_KILL`. Wait again briefly so everything is reaped.
- [ ] Log `SHUTDOWN remaining=0` last.
- [ ] Needs M2's real `wait_for_event()` (#4, #5) to test properly; coordinate with chicenwangs.

**Done when:** exit with a running, a paused and a `stubborn` job → all three are gone in `ps`, and the log shows `STOP_REQ`, `FORCE_KILL` for stubborn, and `SHUTDOWN remaining=0`.

## Step 3 · Your tests (issues #14, #16) — week 4

- [ ] **T3:** two jobs; pause one while the other keeps running; resume; it continues.
- [ ] **T5:** Ctrl+C with live jobs (including a paused one) in the menu, and in a script during `wait`; menu Exit; script `exit` and end of file. `ps` before and after, plus the final `SHUTDOWN` line. Show the fallback with `stubborn`.
- [ ] Add the results to `docs/test-results.md`.

## Step 4 · Report and admin — week 4

- [ ] §2: signal control and shutdown order.
- [ ] §4 group summary of AI use, and **Appendix A** (the AI disclosure table), both built from everyone's `docs/ai-log/` files.
- [ ] §7 Conclusion, and the README's **Known limitations** section (the same points).
- [ ] **Final check before submitting:** unzip the ZIP in a clean folder, build from the README, run `demo.jobs`, open the repo and video links.

## Before the practical check, be able to explain

SIGSTOP vs SIGTERM vs SIGKILL (which can be caught or ignored) · why SIGCONT after SIGTERM for a paused job · why `kill()` still succeeds on a job that has just ended · why a grace period then SIGKILL · why never PID 0 or -1.

## Everyone, all project long

- **Stuck?** Ask in the WhatsApp group or comment on your GitHub issue. If someone else's part blocks you for more than a day, say so straight away.
- **The report** is written in our shared report document (we agree where at the first meeting), not in the repo. Put your sections there.
- **Log AI use as you go** in `docs/ai-log/M3.md` (one row per real use). Don't reconstruct it at the end. Never fake logs, screenshots, commits or test results.
- **Record test results** in `docs/test-results.md` as you run them, and save terminal screenshots in `docs/evidence/`, named by test (e.g. `T4-ps-check.png`).
- Write **your own §4 reflection**: one feature/change/test you did (point to a file, commit or test ID), one technical decision and why, how you checked it and what you learned, and your AI use (or a non-use declaration).
- **Record your segment** of the video: demonstrate your part and explain one process or signal decision.
- **Prepare for the practical check** (no AI, 3-4 minutes): you may be asked about *any* module. On **Thu 17 Dec** we do a one-hour walkthrough where each person explains their module to the others.

## Where things are

| What | Where |
|---|---|
| The contract | `src/jobs.h` |
| Your AI context file | `docs/ai-context/M3.md` |
| Your AI log | `docs/ai-log/M3.md` |
| Test results | `docs/test-results.md` |
| Team brief images | `docs/brief/` |
| Workflow rules | `docs/WORKFLOW.md` |
