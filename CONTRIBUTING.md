# How we work

## One ticket = one branch = one pull request
1. Pick a ticket on the project board and move it to **In Progress**.
2. Make a branch named after it (the name is in the ticket), e.g.:
   ```
   git checkout main
   git pull
   git checkout -b t07-voice-mixing
   ```
3. Commit and push your work to that branch.
4. Open a pull request into `main`. Its description must include `Closes #<issue number>` (also in the ticket). When it merges, GitHub closes the issue and the board moves it to **Done**.
5. Someone else looks at the pull request before it merges.

## Rules
- **`main` must always build.** Never push straight to `main`.
- **Your code goes in your own files** (`voices.c`, `link.c`, …), not in `main.c`. Each ticket says which files.
- **In CubeMX-generated files** (`main.c`, `stm32l4xx_it.c`, `freertos.c`, …), write only between `/* USER CODE BEGIN ... */` and `/* 
- **Stuck on a ticket?** Add the `help wanted` label so a teammate can jump in.
- **Design question?** Open an issue with the `question` label.

USER CODE END ... */`. When CubeMX regenerates code, it deletes anything outside those markers.
- **Only one person edits a board's `.ioc` file at a time.** Say so in the group chat before you start. Merge conflicts in `.ioc` files are very hard to fix by hand.
- **`common/` is shared by both boards.** A change there needs review from both the **controller lead** and the **RTOS lead**, because a mismatch breaks the board link.
- **Measurements go in `docs/measurements/`:** date, setup, result, and scope screenshots. The final report uses them.
- **Bugs found while testing:** open a new issue with the `bug` label.

## Folders
| Folder | Who works there |
|---|---|
| `synth/` | audio and rtos tickets, plus the synth side of controller and pc tickets |
| `controller/` | controller tickets |
| `common/` | controller + rtos (both review) |
| `pc/` | pc tickets |
| `docs/` | everyone |
