// studentfile.c
// Author: Dubem Obinna-Esiowu
// Purpose: Loads students from, and saves students to, students.txt.
//          Each line of the file is:  ID FirstName LastName

#include <stdio.h>
#include "studentfile.h"

int loadStudents(struct Student list[], int max, int* complete)
{
    FILE* fptr = NULL;
    struct Student student;
    int count = 0;
    int result = 0;
    errno_t err = 0;

    if (list == NULL || max <= 0 || complete == NULL)
    {
        return -1;
    }
    *complete = 0;

    err = fopen_s(&fptr, STUDENT_FILE, "r");
    if (err != 0 || fptr == NULL)
    {
        return -1;
    }

    while (1)
    {
        // Read one line: a number and two words. The result is how many
        // items were read, so 3 means the whole line was good.
        result = fscanf_s(fptr, "%d %49s %49s",
            &student.studentID,
            student.firstName, (unsigned)sizeof(student.firstName),
            student.lastName, (unsigned)sizeof(student.lastName));

        if (result != 3 || count == max)
        {
            break;
        }

        list[count] = student;   // a structure can be copied with =
        count++;
    }

    // EOF means we reached the end of the file normally. Anything else
    // means we stopped early because of a bad line or a full array.
    if (result == EOF)
    {
        *complete = 1;
    }

    fclose(fptr);
    return count;
}

int saveStudents(const struct Student list[], int count)
{
    FILE* fptr = NULL;
    int i = 0;
    errno_t err = 0;

    if (list == NULL || count < 0)
    {
        return 0;
    }

    err = fopen_s(&fptr, STUDENT_FILE, "w");   // "w" starts the file fresh
    if (err != 0 || fptr == NULL)
    {
        return 0;
    }

    for (i = 0; i < count; i++)
    {
        fprintf(fptr, "%d %s %s\n",
            list[i].studentID, list[i].firstName, list[i].lastName);
    }

    fclose(fptr);
    return 1;
}