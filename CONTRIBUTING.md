\# How we work



\## Branches

\- main is always buildable. Do not push directly to main.

\- Create a branch for your piece of work:

&#x20; git checkout -b feature/students

\- Name branches feature/<what>, fix/<what> or docs/<what>.



\## Pull requests

1\. Commit small, with clear messages ("Add StudentRepository CRUD").

2\. Push your branch and open a pull request into main.

3\. The project lead reviews and merges.

4\. Before you start new work: git checkout main, then git pull.



\## File ownership (important for Visual C++)

Windows Forms .h files contain generated designer code that merges badly.

\- Each form has exactly one owner. Only the owner edits that form's files.

\- Only the project lead edits frmMain.h, mainProgram.cpp and the shared classes

&#x20; in entities/, data/ and services/.

\- Ask before touching a file you do not own.



\## Database changes

\- Never change a table directly in phpMyAdmin without updating database/01\_schema.sql.

\- If you need a new column, tell the project lead, who updates the schema and tells everyone.

\- Everyone uses the same local setup: database uarms, user root, empty password.



\## Do not commit

\- Passwords, personal details or build output (.gitignore covers build folders).

