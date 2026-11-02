# Setup steps (Windows PowerShell)

Steps 1–3 are already done.

1. ✅ `gh auth login`
2. ✅ `gh auth refresh -s project`
3. ✅ Repo created at `C:\Users\Saboor\dev\engr844_stm32_synth`

## 4. Unzip the files into the repo
```
cd $HOME\dev\engr844_stm32_synth
Expand-Archive -Path "$HOME\Downloads\engr844_stm32_synth_setup.zip" -DestinationPath . -Force
dir
```
You should see `README.md`, `CONTRIBUTING.md`, `planning`, `controller`, `synth`, `common`, `pc`, `docs`.

## 5. Check Python
```
python --version
```
If it says "not found" or opens the Microsoft Store, install it: `winget install Python.Python.3.12`, then close and reopen PowerShell.

## 6. Check your Git name and email (used on commits)
```
git config --global user.name
git config --global user.email
```
If either is empty:
```
git config --global user.name "Abdul Saboor"
git config --global user.email "<your GitHub email>"
```

## 7. Commit and push the files
```
git add .
git commit -m "Project setup: README, contributing rules, planning files"
git push -u origin main
```
If `git push` complains that `main` doesn't exist, run `git branch -M main` first, then push again.

## 8. Start Claude Code in the repo folder
```
claude
```

## 9. Paste this into Claude Code
```
Read planning/INSTRUCTIONS.md and follow it. Do the dry run first and wait for my OK.
```

## 10. After it finishes
- Open the board → **New view** → **Board**.
- Check the repo's **Issues**, **Milestones** and **Projects** tabs on GitHub.

## Later
- **Invite teammates:**
  ```
  gh api -X PUT repos/abdul23saboor/engr844_stm32_synth/collaborators/codebydaivik
  gh api -X PUT repos/abdul23saboor/engr844_stm32_synth/collaborators/huynguyen1017
  gh api -X PUT repos/abdul23saboor/engr844_stm32_synth/collaborators/<Adnan's username>
  ```
- **Protect `main`** once GitHub Education (Pro) is approved: repo **Settings → Branches → Add rule** for `main`, tick "Require a pull request before merging."
