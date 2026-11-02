# Instructions for Claude Code

Goal: create this repo's GitHub labels, milestones, issues and project board from the files in `planning/`, using the GitHub CLI (`gh`). The person running you is new to this; explain each step in one or two plain sentences.

## Files
- `labels.yml`: 6 labels
- `milestones.yml`: 9 milestones (M0–M8)
- `tickets/T01-…md` to `T37-…md`: one file per issue. The block between the `---` lines is data (id, title, labels, milestone, depends_on); everything below it is the issue text, used exactly as written.
- `create_github_items.py`: does all the work. Already written and tested against a simulated `gh`.

## Rules
- **Do not edit the ticket files, labels or milestones.** If something looks wrong, tell the user instead.
- Only edit `create_github_items.py` if it fails because of a bug in the script itself. Explain the fix before making it.
- Run commands from the repo root. The machine is Windows (PowerShell). Use `python`; if that's not found, try `py`.
- Never delete issues, labels, milestones or projects.

## Steps
1. **Check the login:** run `gh auth status`. "Token scopes" must include `project`. If it doesn't, ask the user to run `gh auth refresh -s project`, then stop.
2. **Check the files:** run `python planning/create_github_items.py --offline`. It must print `OK  files: 6 labels, 9 milestones, 37 tickets`.
3. **Dry run:** run `python planning/create_github_items.py`. It only reads from GitHub and prints what it would create. Show the user a short summary and **wait for their OK**.
4. **Apply:** after the user says OK, run `python planning/create_github_items.py --apply`.
   - It creates the labels, milestones and 37 issues, then edits each issue so references like `T05` become real links (`#5`), and fills in `Closes #N`.
   - Then it creates the **STM32 Synth** project board and adds every issue with status **Todo**.
   - It's safe to rerun: anything that already exists is skipped.
5. **Report:** tell the user how many of each were created and give the board's link.
6. **Remind the user of the manual steps** (the `gh` CLI can't do these):
   - Open the board → **New view** → **Board** (columns come from the Status field: Todo / In Progress / Done).
   - Optional: delete GitHub's default labels they won't use (`documentation`, `duplicate`, `enhancement`, `good first issue`, `help wanted`, `invalid`, `question`, `wontfix`). The `bug` label is ours; keep it.
