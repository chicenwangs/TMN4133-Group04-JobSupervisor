# How we use GitHub

GitHub is worth 2 marks (collaboration history, plus a usable repo and README). Report §5 must link each member's work to commits or pull requests and explain one example of review, so every change goes through a pull request.

## Rules

GitHub doesn't enforce these rules on a free private repo, so they only work if all four of us stick to them.

1. **Nobody pushes straight to `main`.** Branch → pull request → review → merge.
2. **One issue per feature**, and one branch per issue: `feat/short-name`. The pull request says `Closes #N`.
3. **Commit from your own GitHub account**, small and often, with clear messages: "Add SIGCHLD self-pipe", not "update" or "final".
4. **Worked on something together?** Add a line at the end of the commit message: `Co-authored-by: Name <email>`.
5. **The `build` check must be green** (GitHub Actions builds with `-Wall -Wextra -Werror`).
6. **One approval before merging.** The author merges after approval, using the default "Create a merge commit" so every commit stays in the history.
7. **`src/jobs.h` is the contract.** Changes get the `contract` label and all four members must see them before merging.
8. **Found a bug?** Open an issue and fix it in a pull request.
9. **The submitted version is tagged `v1.0`** (the report needs the tag or commit ID).

## Review rotation

| Pull requests from | Are reviewed by |
|---|---|
| M1 (dygnrbtrsy) | M4 (Walisj) |
| M2 (chicenwangs) | M1 (dygnrbtrsy) |
| M3 (scrlettlove) | M2 (chicenwangs) |
| M4 (Walisj) | M3 (scrlettlove) |

## Milestones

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
