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

| # | Where | Input | Expected result |
|---|---|---|---|
| 1 | Student ID | `1` | Valid |
| 2 | Student ID | `9999999` | Valid |
| 3 | Student ID | `0` | Invalid |
| 4 | Student ID | `10000000` | Invalid |
| 5 | Student ID | `-5` | Invalid |
| 6 | Name | `Mary-Jane` | Valid |
| 7 | Name | `O'Brien` | Valid |
| 8 | Name | `Anne2` | Invalid (digit) |
| 9 | Name | empty | Invalid |
| 10 | Score | `0` | Accepted |
| 11 | Score | `100` | Accepted |
| 12 | Score | `85.5` | Accepted |
| 13 | Score | `101` | Rejected, asks again |
| 14 | Score | `-1` | Rejected, asks again |
| 15 | Score | `abc` | Rejected, asks again |
| 16 | Main menu | `abc` | Error shown once, menu appears again |
| 17 | Main menu | `10` | "select a number from 1 to 9" |
| 18 | Main menu | `-1` | "Negative numbers are not allowed" |
| 19 | Search by ID | `abc`, then a real ID | Asks again, then finds the student |
| 20 | Search by ID | An ID that does not exist | "No student with ID ... exists." |
| 21 | Display all | Student with no grades | Row, then "No grades recorded." |
| 22 | Display all | Student with grades | Row, then Assignments and Tests lines |
| 23 | Register assignment grades | Existing student ID; assignment grades `80`, `90` | Both grades are accepted and saved for that student. |
| 24 | Register test grades | Existing student ID; test grades `70`, `85` | Both grades are accepted and saved for that student. |
| 25 | Grade entry | `0` | Accepted as the lowest allowed grade. |
| 26 | Grade entry | `100` | Accepted as the highest allowed grade. |
| 27 | Grade entry | `101` | Rejected; program asks for the grade again. |
| 28 | Grade entry | `-1` | Rejected as a grade and asks again, unless `-1` is the documented cancel option. |
| 29 | Grade entry | `abc` | Rejected as non-numeric input; program asks for a valid grade. |
| 30 | Save and read grade record | Register assignment and test grades, then read the student's grade record | The saved grades can be read back and belong to the correct student ID. |
| 31 | Assignment average | Assignment grades: `80`, `90` | Assignment average is `85`. |
| 32 | Test average | Test grades: `60`, `80`, `100` | Test average is `80`. |
| 33 | Overall average | Assignments: `80`, `90`; tests: `60`, `80`, `100` | Overall average is `82` (total `410` divided by `5` grades). |
| 34 | Student with no assignment grades | Student has no recorded assignment grades | Program avoids division by zero and displays an appropriate no-assignment-grades message. |
| 35 | Student with no test grades | Student has no recorded test grades | Program avoids division by zero and displays an appropriate no-test-grades message. |
| 36 | Student with no grades | Student has no recorded assignment or test grades | Program displays an appropriate no-grades message and does not calculate an average. |
| 23 | Add student | ID 104, first name Charlisle, last name Cullen	Student saved, file goes from 3 to 4 lines |
| 24 | Add student | ID 101 (already exists), then 104 | Verifies ID still exits, asks again, only 104 is added and 101 is still Sarah |
| 25 | Add student | 12abc, then 104 | Rejected, asks again, ID 12 is never saved |
| 26 | Add student | 0, then 104 | Rejected, asks again, ID 0 is never saved |
| 27 | Add student | 5005 extra, then 104 | Whole line rejected, 5005 is not saved |
| 28 | Remove student | Option 1, ID 102 (middle) | Student removed, 2 lines left, 101 and 103 remain |
| 29 | Remove student | Option 1, ID 101 (first) | Student removed, 2 lines left |
| 30 | Remove student | Option 1, ID 103 (last)	Student removed, 2 lines left | 
| 31 | Remove student | File with only student 400, option 1, ID 400 | Student removed, file is empty |
| 32 | Remove student | Option 2 (cancel) | "Student removal cancelled", file unchanged (3 lines) |
| 33 | Remove student | Option 1, ID 999, then option 1, ID 101	| First ID not found, back to the menu, then 101 is removed | 
| 34 | Remove student | abc, then 2	"Invalid input! Enter numbers only", menu appears again, nothing removed |
| 35 | Remove student | students.txt does not exist, option 1, ID 101 | "Unable to open student file.", no file is created |
| 36 | Remove student | Option 1, ID abc, then 102 | Asks again, then 102 is removed |
| 37 | Marks | 80, 50, 100, 0 | Accepted |
| 38 | Marks | -5 | Rejected |
| 39 | Marks | 105 | Rejected |
| 40 | Grade file | Student 101, assignments 80 and 90, tests 70 and 85 | Saved to the file and read back with the same values |

The same table is in `Test_Cases_Dubem.docx`.
