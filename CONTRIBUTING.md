# How we work

## Branches
- `main` is always buildable. Team members do not push directly to `main`.
- Create a branch for your piece of work:

      git checkout -b feature/students

- Name branches `feature/<what>`, `fix/<what>` or `docs/<what>`.

## Pull requests
1. Commit small, with clear messages ("Add StudentRepository CRUD").
2. Push your branch and open a pull request into `main`.
3. The project lead reviews and merges.
4. Before you start new work, run `git checkout main`, then `git pull`.

## File ownership (important for Visual C++)
Windows Forms `.h` files contain generated designer code that merges badly.
- Each form has exactly one owner. Only the owner edits that form's files.
- Only the project lead edits `frmMain.h`, `mainProgram.cpp` and the shared classes in `entities/`, `data/` and `services/`.
- Ask before touching a file you do not own.

## Database changes
- Never change a table directly in phpMyAdmin without updating `database/01_schema.sql`.
- If you need a new column, tell the project lead, who updates the schema and tells everyone.
- Everyone uses the same local setup: database `uarms`, user `root`, empty password.

## Naming conventions
- Names say exactly what they hold, in plain English. Avoid stock names like `data`, `temp`, `result`, `dt` and `btnSave`.
- Standard conventions stay normal: loop index `i`, getters and setters, event parameters `sender` and `e`, and framework names.
- Database: primary keys are `<thing>_no`, dates end in `_on`, timestamps end in `_at`, and switches are plain words (`account_enabled`).
- Controls use a role prefix plus meaning, for example `buttonSaveRecord`, `inputGivenName` and `comboProgramme`.
- Student access to grades goes through the `v_` views only, never through `grade_entries` directly.

## Do not commit
- Passwords, personal details or build output (`.gitignore` covers the build folders).
