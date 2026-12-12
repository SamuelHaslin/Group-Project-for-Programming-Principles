# Student Grade Manager

**PROG71990 Programming Principles, Group Project (Option 2)**

Group members:
- Dubem Mezzu Obinna-Esiowu
- Samuel Sesay
- Sarah Mukhtaramed Shaikh
- Vanshika Arora

A console program in C that manages student records and grades. Student records are stored in `students.txt` and grades are stored in `grades.txt`.

## Build instructions (Visual Studio)

1. Open the solution `Group_Project_Student Grade Manager` in Visual Studio.
2. Set the configuration to **Debug** and the platform to **x64**.
3. Press **Ctrl+Shift+B** to build. The Output window should say `1 succeeded`.
4. Press **Ctrl+F5** to run the program without the debugger.

`students.txt` and `grades.txt` must be in the project folder (the folder that contains the `.c` files). If they do not exist, the program creates them when the first record is saved.

## Menu

1. Add a New Student
2. Remove a Student
3. Search for a Student (by ID or by name)
4. Record Student Grades
5. Calculate Student Average
6. Display All Students and Grades
7. Update Student Information
8. Update Student Grades
9. Exit

## File formats

- `students.txt`: one student per line: `ID FirstName LastName`
- `grades.txt`: one line per student: `ID assignmentCount grades... testCount grades...`

## Division of labour

| Member | Work |
|---|---|
| Dubem Mezzu Obinna-Esiowu | Validation (names, student ID, course code, score 0 to 100), search by ID and name, update student information, display all students with grades, student file loading and saving, this README |
| Samuel Sesay | Integration and merging, add student, deleting a student, validation of characters in the id of adding and deleting students, divided the tasks among the group members, testing for Vanshika's functions, final zip check |
| Sarah Mukhtaramed Shaikh | Main menu options, Student averages, automated tests for Dubem's functions |
| Vanshika Arora | Grade records: record a grade, update a grade, reading grade lines, grade invalid input checks, Test cases for adding a student and removing a student, editing and finalizing README|

## Source files

| File | Purpose |
|---|---|
| `main.c`, `menu.c` | Program start and the main menu |
| `student.c` | Add and remove a student |
| `grading.c` | Record, calculate and update grades |
| `validation.c` | Rules for names, student ID, course code |
| `search.c` | Find a student by ID or by name |
| `update.c` | Change a student's name |
| `interactive.c` | Screens for search, update and display all |
| `studentfile.c` | Load and save `students.txt` |

## Test cases

Each row can be run by typing the input into the running program.

here is the new version to past in: 
 
includes both manual tests--that can be run by typing the input into the running program--and automated tests.
 
| # | Where | Input | Expected result | Manual |
|---|---|---|---|
| 1 | Score | `85.5` | Accepted |
| 2 | Score | `101` | Rejected, asks again |
| 3 | Score | `-1` | Canceled |
| 4 | Score | `abc` | Rejected, asks again |
| 5 | Main menu | `abc` | Error shown once, menu appears again |
| 6 | Main menu | `10` | "select a number from 1 to 9" |
| 7 | Main menu | `-1` | "Negative numbers are not allowed" |
| 8 | Search by ID | `abc`, then a real ID | Asks again, then finds the student |
| 9 | Search by ID | An ID that does not exist | "No student with ID ... exists." |
| 10 | Display all | Student with no grades | Row, then "No grades recorded." |
| 11 | Display all | Student with grades | Row, then Assignments and Tests lines |
| 12 | Register assignment grades | Existing ID; grades `80`, `90` | Both grades accepted and saved |
| 13 | Register test grades | Existing ID; grades `70`, `85` | Both grades accepted and saved |
| 14 | Assignment average | Grades `80`, `90` | Average is `85` |
| 15 | Test average | Grades `60`, `80`, `100` | Average is `80` |
| 16 | Overall average | Assignments `80`, `90`; tests `60`, `80`, `100` | Average is `82` (`410` / `5`) |
| 17 | No assignment grades | Student has none | No-assignment-grades message, no division by zero |
| 18 | No test grades | Student has none | No-test-grades message, no division by zero |
| 19 | No grades at all | Student has none | No-grades message, no average calculated |
 
| # | Where | Input | Expected result | Automated | 
|---|---|---|---|
| 20 | Student ID | `1` | Valid |
| 21 | Student ID | `9999999` | Valid |
| 22 | Student ID | `0` | Invalid |
| 23 | Student ID | `10000000` | Invalid |
| 24 | Student ID | `-5` | Invalid |
| 25 | Name | `Mary-Jane` | Valid |
| 26 | Name | `O'Brien` | Valid |
| 27 | Name | `Anne2` | Invalid (digit) |
| 28 | Name | empty | Invalid |
| 29 | Score | `0` | Accepted |
| 30 | Score | `100` | Accepted |
| 31 | Save and read grades | Save assignment and test grades, read them back | Same grades, same student ID |
| 32 | Search by ID | `102` in a file with `101`, `102`, `103` | Found: Ali Khan |
| 33 | Search by ID | `999` (not in the file) | Not found |
| 34 | Search by ID | `students.txt` missing, ID `101` | Not found, no crash |
| 35 | Search by name | `Maria`, `Lopez` | Found, ID `103` |
| 36 | Search by name | `sarah`, `SHAIKH` | Not found (case sensitive) |
| 37 | Search by name | `Sarah`, `Khan` | Not found |
| 38 | Search by name | `John`, `Smith` | Not found |
| 39 | Update student | ID `102`, names `Omar`, `Ahmed` | Updated to Omar Ahmed |
| 40 | Update student | ID `102`, names `Omar`, `Ahmed` | Others unchanged, still 3 lines |
| 41 | Update student | ID `999` | "Not found", nothing changed |
| 42 | Update student | ID `102`, first name `Omar1` | Rejected, old name Ali kept |
| 43 | Update student | ID `102`, first name empty | Rejected |
| 44 | Update student | `students.txt` missing, ID `102` | File error |
| 45 | Update student | Line 2 is `abc def ghi`, ID `101` | File error, file keeps 3 lines |
| 46 | Read grade line | `101 2 80.00 90.50 101 1 70.00` | Read correctly |
| 47 | Read grade line | File with two lines | Both read, third read finds nothing |
| 48 | Read grade line | `101 2 80 90101 0` | Not read (numbers stuck together) |
| 49 | Read grade line | `101 21` | Not read (too many grades) |
| 50 | Read grade line | Empty file | Nothing read |
| 51 | Update one grade | Change second assignment grade to `95` | Only that grade changes |
| 52 | Load all students | File with `101`, `102`, `103` | 3 loaded, list complete |
| 53 | Load all students | Empty file | 0 loaded, list complete |
| 54 | Load all students | `students.txt` missing | Fails (returns `-1`) |
| 55 | Load all students | Line 2 is `abc def ghi` | Stops after 1, list incomplete |
| 56 | Save then load students | Save `201 Eva Green`, `202 Tom Brown` | Same 2 students loaded |
| 57 | Add student | `104`, `Charlisle`, `Cullen` | Saved, file goes from 3 to 4 lines |
| 58 | Add student | `101` (exists), then `104` | Asks again, only `104` added |
| 59 | Add student | `12abc`, then `104` | Rejected, `12` never saved |
| 60 | Add student | `0`, then `104` | Rejected, `0` never saved |
| 61 | Add student | `5005 extra`, then `104` | Whole line rejected, `5005` not saved |
| 62 | Remove student | Option `1`, ID `102` (middle) | Removed, 2 lines left |
| 63 | Remove student | Option `1`, ID `101` (first) | Removed, 2 lines left |
| 64 | Remove student | Option `1`, ID `103` (last) | Removed, 2 lines left |
| 65 | Remove student | Only student `400`, option `1`, ID `400` | Removed, file empty |
| 66 | Remove student | Option `2` (cancel) | File unchanged (3 lines) |
| 67 | Remove student | Option `1`, ID `999`, then option `1`, ID `101` | Not found, back to menu, `101` removed |
| 68 | Remove student | `abc` at the menu, then `2` | Menu again, nothing removed |
| 69 | Remove student | `students.txt` missing, option `1`, ID `101` | "Unable to open student file.", no file created |
| 70 | Remove student | Option `1`, ID `abc`, then `102` | Asks again, then `102` removed |
| 71 | Grade registration | `-5` | Rejected |
| 72 | Grade registration | `105` | Rejected |
 