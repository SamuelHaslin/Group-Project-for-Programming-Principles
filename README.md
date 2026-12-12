# Student Grade Manager

PROG71990 Programming Principles, Group Project (Option 2)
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
| Dubem Mezzu Obinna-Esiowu | Validation (names, student ID, course code, score 0 to 100), search by ID and name, update student information, display all students with grades, student file loading and saving, this README, final zip check |
| Samuel Sesay | Integration and merging, add student, deleting a student, validation of characters in the id of adding and deleting students, divided the tasks among the group members, testing for vanshika's functions |
| Sarah Mukhtaramed Shaikh | Main menu options, Student averages, automated tests for Dubem's functions |
| Vanshika Arora | Grade records: record a grade, update a grade, reading grade lines |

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

| # | Where | Input | Expected result |
|---|---|---|---|
| 1 | Course code | `PROG71990` | Valid |
| 2 | Course code | `prog71990` | Valid, stored as `PROG71990` |
| 3 | Course code | `CS1` | Invalid (shorter than 4) |
| 4 | Course code | `PROG719901234` | Invalid (longer than 12) |
| 5 | Course code | `PROG 7199` | Invalid (space) |
| 6 | Course code | `PROG-7199` | Invalid (symbol) |
| 7 | Course code | empty | Invalid |
| 8 | Student ID | `1` | Valid |
| 9 | Student ID | `9999999` | Valid |
| 10 | Student ID | `0` | Invalid |
| 11 | Student ID | `10000000` | Invalid |
| 12 | Student ID | `-5` | Invalid |
| 13 | Name | `Mary-Jane` | Valid |
| 14 | Name | `O'Brien` | Valid |
| 15 | Name | `Anne2` | Invalid (digit) |
| 16 | Name | empty | Invalid |
| 17 | Score | `0` | Accepted |
| 18 | Score | `100` | Accepted |
| 19 | Score | `85.5` | Accepted |
| 20 | Score | `101` | Rejected, asks again |
| 21 | Score | `-1` | Rejected, asks again |
| 22 | Score | `abc` | Rejected, asks again |
| 23 | Main menu | `abc` | Error shown once, menu appears again |
| 24 | Main menu | `10` | "select a number from 1 to 9" |
| 25 | Main menu | `-1` | "Negative numbers are not allowed"|
| 25 | Search by ID | `abc`, then a real ID | Asks again, then finds the student |
| 26 | Search by ID | An ID that does not exist | "No student with ID ... exists." |
| 27 | Display all | Student with no grades | Row, then "No grades recorded." |
| 28 | Display all | Student with grades | Row, then Assignments and Tests lines |

The same table is in `Test_Cases_Dubem.docx`.
