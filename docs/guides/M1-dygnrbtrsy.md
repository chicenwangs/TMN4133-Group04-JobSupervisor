# Your guide: M1 · Launch (dygnrbtrsy)

**Your part:** starting the jobs. **Your files:** `src/jobs.c`, `workloads/backup.c`, `workloads/report.c`, `workloads/stubborn.c`, `Makefile`.
**Your issues:** code #2, #3 · tests #12 (T1), #13 (T2).
**You review** pull requests from M2 (chicenwangs). **Your reviewer** is M4 (Walisj).

Read the whole guide once, then work through it in order. The checklists match the boxes in your GitHub issues, so tick them there as you finish. If a term is new to you, see `docs/brief/` or ask your AI using your context file.

## Your work at a glance

| Step | What | Issue | Due |
|---|---|---|---|
| 0 | Set up | — | Mon 30 Nov |
| 1 | Job table and `start_job()` | #2 | **Wed 2 Dec** |
| 2 | Workloads | #3 | `backup` Sun 6 Dec, all Sun 13 Dec |
| 3 | Tests T1, T2 | #12, #13 | Sat 19 Dec |
| 4 | Report §1, §2 part, §3, README | — | Sat 19 Dec |

**Your tasks live on GitHub as issues.** Each issue is one task; its label (`M1`) says it's yours, and its milestone is the due date. Issue #1 is for all four of us. [Open your issue list](https://github.com/chicenwangs/TMN4133-Group04-JobSupervisor/issues?q=is%3Aissue+label%3AM1).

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
7. **Using AI?** Open `docs/ai-context/M1.md`, copy the whole file, and paste it as the first message of each new AI chat.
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

Your part is due on Wed 2 Dec, before M4's menu exists, so check it with a test program:

1. Create `scratch/try_jobs.c` with a `main()` that calls `start_job("backup")`, `start_job("report")` and `start_job("nope")` (must be rejected), then starts three more `backup` jobs. The last of those is the 5th active job and must be rejected. Print every record with `job_count()` and `job_at()`, then `sleep(10)` so you can look at the children. Tip: write the real `backup` first (Step 2); the placeholder exits at once, so its child shows as `Z` in `ps`.
2. Build and run: `make && make scratch/try_jobs && ./scratch/try_jobs`
3. While it sleeps, in a second terminal: `ps -o pid,ppid,pgid,stat,cmd --ppid <driver PID>`. Each child's PGID should equal its own PID: that's `setpgid()` working.
4. Exec failure: `mv workloads/report workloads/report.bak`, then run `./scratch/try_jobs` again (not `make`, which would rebuild `report`). You should see your error message from the child. Then move the file back.

## Step 1 · Job table and `start_job()` (issue #2) — merge by **Wed 2 Dec**

Everyone else plugs into this, so it comes first. Branch: `feat/job-table`.

- [ ] In `src/jobs.c`, keep a `static` array of `job_t` records, a count, and the next job ID (starts at 1).
- [ ] Implement `find_job`, `find_job_by_pid`, `job_count`, `job_at`, `active_job_count` (running + paused).
- [ ] `start_job(name)`: reject unknown names, a 5th active job and starting during shutdown, each with a clear message and a `FAIL` log line.
- [ ] `fork()`. If it fails: `perror`, log, return -1, and don't register anything.
- [ ] In the child: `setpgid(0, 0)`, then `execl("./workloads/<name>", ...)`. If exec returns: print the error to stderr and call `_exit(127)`.
- [ ] In the parent: add the record (id, pid, name, running), log `START`, print `Started job N (pid P)`, return the id.
- [ ] `make` with no warnings → pull request `Closes #2` → reviewer: **Walisj (M4)**.

**Done when:** your `scratch/try_jobs` checks pass. After M4's menu is merged, Start shows a job ID and PID and `list` shows it running.

## Step 2 · The workloads (issue #3) — `backup` by **Sun 6 Dec**, all three by **Sun 13 Dec**

Branch: `feat/workloads`. Keep them short, predictable, and quiet (one line at start, one at the end).

- [ ] `backup`: runs about 10 s (e.g. 10 × `sleep(1)`), exits 0. Long enough to pause and resume.
- [ ] `report`: runs about 3 s, exits with a fixed non-zero code (e.g. 3).
- [ ] `stubborn`: ignores SIGTERM (`signal(SIGTERM, SIG_IGN)`), runs about 30 s. Only for the SIGKILL fallback demo.
- [ ] Write their durations and exit codes in the README. Make clear that `backup` and `report` are the two documented workloads and `stubborn` is only a test helper for the SIGKILL fallback (T5).

## Step 3 · Your tests (issues #12, #13) — week 4

- [ ] **T1:** `make` (capture the command, the clean result and `gcc --version`). Start `backup` and `report` → different job IDs and PIDs.
- [ ] **T2:** `backup` exits 0; `report` exits with its code. Exec failure: `mv workloads/report workloads/report.bak`, `start report` → recorded as exit code 127 and the supervisor still works; then move it back.
- [ ] Add each result to `docs/test-results.md` with screenshots and matching `jobs.log` lines.

## Step 4 · Report and admin — week 4

- [ ] §1 Introduction (scenario, objectives, scope, Linux and GCC version, the workloads, LU3/LU4).
- [ ] §2 fork/exec part + the **parent-child diagram**.
- [ ] README: build steps and the workloads section (M4 fills in "Script syntax", M3 fills in "Known limitations").
- [ ] **§3 test table + Appendix B:** collect everyone's rows from `docs/test-results.md`.
- [ ] Do the final clean run that produces the `jobs.log` we submit.

## Before the practical check, be able to explain
`fork()` return values · what `exec` replaces · why `_exit(127)` · why `setpgid(0, 0)` · how a failed exec shows up in `list` and the log.

## Everyone, all project long

- **Stuck?** Ask in the WhatsApp group or comment on your GitHub issue. If someone else's part blocks you for more than a day, say so straight away.
- **The report** is written in our shared report document (we agree where at the first meeting), not in the repo. Put your sections there.
- **Log AI use as you go** in `docs/ai-log/M1.md` (one row per real use). Don't reconstruct it at the end. Never fake logs, screenshots, commits or test results.
- **Record test results** in `docs/test-results.md` as you run them, and save terminal screenshots in `docs/evidence/`, named by test (e.g. `T4-ps-check.png`).
- Write **your own §4 reflection**: one feature/change/test you did (point to a file, commit or test ID), one technical decision and why, how you checked it and what you learned, and your AI use (or a non-use declaration).
- **Record your segment** of the video: demonstrate your part and explain one process or signal decision.
- **Prepare for the practical check** (no AI, 3-4 minutes): you may be asked about *any* module. On **Thu 17 Dec** we do a one-hour walkthrough where each person explains their module to the others.

## Where things are

| What | Where |
|---|---|
| The contract | `src/jobs.h` |
| Your AI context file | `docs/ai-context/M1.md` |
| Your AI log | `docs/ai-log/M1.md` |
| Test results | `docs/test-results.md` |
| Team brief images | `docs/brief/` |
| Workflow rules | `docs/WORKFLOW.md` |
