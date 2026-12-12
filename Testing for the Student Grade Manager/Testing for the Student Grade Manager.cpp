// made by Sarah
#include "CppUnitTest.h"
#include <stdio.h>
#include <string.h>

extern "C"
{
#include "../Group_Project_Student Grade Manager/student.h"
#include "../Group_Project_Student Grade Manager/studentfile.h"
#include "../Group_Project_Student Grade Manager/search.h"
#include "../Group_Project_Student Grade Manager/update.h"
#include "../Group_Project_Student Grade Manager/validation.h"
#include "../Group_Project_Student Grade Manager/grading.h"

	// These two are written in grading.c but are not listed in grading.h
	int readGradeLine(FILE* ptr, int* id, int* assignCount, float assignGrades[],
		int* testCount, float testGrades[]);
	void writeGradeLine(FILE* ptr, int id, int assignCount, float assignGrades[],
		int testCount, float testGrades[]);
	int isValidGrade(float grade);
	float calculateAverage(float total, int count);
}

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

// The grade tests use their own file, so the real grades.txt is never touched
#define GRADE_TEST_FILE "grades_test.txt"

namespace TestingfortheStudentGradeManager
{

	// Makes a fresh students.txt with three known students
	void createStudentFile()
	{
		FILE* filePtr = NULL;
		fopen_s(&filePtr, "students.txt", "w");
		if (filePtr != NULL)
		{
			fprintf(filePtr, "101 Sarah Shaikh\n");
			fprintf(filePtr, "102 Ali Khan\n");
			fprintf(filePtr, "103 Maria Lopez\n");
			fclose(filePtr);
		}
	}

	// Makes a students.txt where the second line is badly formatted
	void createBadStudentFile()
	{
		FILE* filePtr = NULL;
		fopen_s(&filePtr, "students.txt", "w");
		if (filePtr != NULL)
		{
			fprintf(filePtr, "101 Sarah Shaikh\n");
			fprintf(filePtr, "abc def ghi\n");
			fprintf(filePtr, "102 Ali Khan\n");
			fclose(filePtr);
		}
	}

	// Counts the lines in students.txt
	int countLines()
	{
		FILE* filePtr = NULL;
		char line[200];
		int count = 0;

		fopen_s(&filePtr, "students.txt", "r");
		if (filePtr == NULL)
		{
			return -1;
		}
		while (fgets(line, sizeof(line), filePtr) != NULL)
		{
			count++;
		}
		fclose(filePtr);
		return count;
	}

	// Makes the grade test file with exactly this text inside
	void createGradeFileWithText(const char* text)
	{
		FILE* filePtr = NULL;
		fopen_s(&filePtr, GRADE_TEST_FILE, "w");
		if (filePtr != NULL)
		{
			fprintf(filePtr, "%s", text);
			fclose(filePtr);
		}
	}

	//Search by ID

	//Makes Scanf read from this test instead of user input 
	void setInput(const char* typed)
	{
		FILE* filePtr = NULL;

		freopen_s(&filePtr, "NULL", "r", stdin); 

		fopen_s(&filePtr, "input_test.txt", "w");
		if (filePtr != NULL)
		{
			fprintf(filePtr, "%s", typed);
			fclose(filePtr);
		}

		freopen_s(&filePtr, "input_test.txt", "r", stdin); 
	}

	TEST_CLASS(SearchByIdTests)
	{
	public:

		TEST_METHOD(IdExists_StudentFound)
		{
			struct Student found;
			createStudentFile();

			int result = findStudentById(102, &found);

			Assert::AreEqual(1, result);
			Assert::AreEqual(102, found.studentID);
			Assert::AreEqual(0, strcmp(found.firstName, "Ali"));
			Assert::AreEqual(0, strcmp(found.lastName, "Khan"));
		}

		TEST_METHOD(IdDoesNotExist_NotFound)
		{
			struct Student found;
			createStudentFile();

			Assert::AreEqual(0, findStudentById(999, &found));
		}

		TEST_METHOD(FileMissing_NotFound)
		{
			struct Student found;
			remove("students.txt");

			Assert::AreEqual(0, findStudentById(101, &found));
		}
	};

	//Search by name

	TEST_CLASS(SearchByNameTests)
	{
	public:

		TEST_METHOD(ExactName_StudentFound)
		{
			struct Student found;
			createStudentFile();

			int result = findStudentByName("Maria", "Lopez", &found);

			Assert::AreEqual(1, result);
			Assert::AreEqual(103, found.studentID);
		}

		TEST_METHOD(DifferentCase_NotFound)
		{
			// The name search is case sensitive, so this must not match
			struct Student found;
			createStudentFile();

			Assert::AreEqual(0, findStudentByName("sarah", "SHAIKH", &found));
		}

		TEST_METHOD(WrongLastName_NotFound)
		{
			struct Student found;
			createStudentFile();

			Assert::AreEqual(0, findStudentByName("Sarah", "Khan", &found));
		}

		TEST_METHOD(UnknownName_NotFound)
		{
			struct Student found;
			createStudentFile();

			Assert::AreEqual(0, findStudentByName("John", "Smith", &found));
		}
	};

	//Update student information

	TEST_CLASS(UpdateStudentTests)
	{
	public:

		TEST_METHOD(ValidNames_UpdateOk)
		{
			struct Student found;
			createStudentFile();

			int result = updateStudentRecord(102, "Omar", "Ahmed");

			Assert::AreEqual(UPDATE_OK, result);

			findStudentById(102, &found);
			Assert::AreEqual(102, found.studentID);
			Assert::AreEqual(0, strcmp(found.firstName, "Omar"));
			Assert::AreEqual(0, strcmp(found.lastName, "Ahmed"));
		}

		TEST_METHOD(OtherStudentsNotChanged)
		{
			struct Student found;
			createStudentFile();

			updateStudentRecord(102, "Omar", "Ahmed");

			findStudentById(101, &found);
			Assert::AreEqual(0, strcmp(found.firstName, "Sarah"));
			Assert::AreEqual(0, strcmp(found.lastName, "Shaikh"));
			Assert::AreEqual(3, countLines());
		}

		TEST_METHOD(IdDoesNotExist_NotFoundCode)
		{
			createStudentFile();

			Assert::AreEqual(UPDATE_NOT_FOUND, updateStudentRecord(999, "Omar", "Ahmed"));
		}

		TEST_METHOD(NameWithDigit_InvalidInput)
		{
			struct Student found;
			createStudentFile();

			int result = updateStudentRecord(102, "Omar1", "Ahmed");

			Assert::AreEqual(UPDATE_INVALID_INPUT, result);

			// The old name must still be there
			findStudentById(102, &found);
			Assert::AreEqual(0, strcmp(found.firstName, "Ali"));
		}

		TEST_METHOD(EmptyName_InvalidInput)
		{
			createStudentFile();

			Assert::AreEqual(UPDATE_INVALID_INPUT, updateStudentRecord(102, "", "Ahmed"));
		}

		TEST_METHOD(FileMissing_FileError)
		{
			remove("students.txt");

			Assert::AreEqual(UPDATE_FILE_ERROR, updateStudentRecord(102, "Omar", "Ahmed"));
		}

		TEST_METHOD(BadLineInFile_FileErrorAndFileNotErased)
		{
			createBadStudentFile();

			int result = updateStudentRecord(101, "Omar", "Ahmed");

			Assert::AreEqual(UPDATE_FILE_ERROR, result);
			// The file must still have its 3 lines
			Assert::AreEqual(3, countLines());
		}
	};

	//Update student grades
	

	TEST_CLASS(GradeFileTests)
	{
	public:

		TEST_METHOD(GoodLine_ReadCorrectly)
		{
			FILE* fPtr = NULL;
			int id = 0;
			int assignCount = 0;
			int testCount = 0;
			float assign[MAX_GRADES];
			float tests[MAX_GRADES];

			createGradeFileWithText("101 2 80.00 90.50 101 1 70.00\n");
			fopen_s(&fPtr, GRADE_TEST_FILE, "r");

			int result = readGradeLine(fPtr, &id, &assignCount, assign, &testCount, tests);
			fclose(fPtr);

			Assert::AreEqual(1, result);
			Assert::AreEqual(101, id);
			Assert::AreEqual(2, assignCount);
			Assert::AreEqual(1, testCount);
			Assert::AreEqual(80.0f, assign[0], 0.01f);
			Assert::AreEqual(90.5f, assign[1], 0.01f);
			Assert::AreEqual(70.0f, tests[0], 0.01f);
		}

		TEST_METHOD(TwoLines_BothReadThenEnd)
		{
			FILE* fPtr = NULL;
			int id = 0;
			int assignCount = 0;
			int testCount = 0;
			float assign[MAX_GRADES];
			float tests[MAX_GRADES];

			createGradeFileWithText("101 2 80.00 90.00 101 0\n 101 0 101 1 70.00\n");
			fopen_s(&fPtr, GRADE_TEST_FILE, "r");

			Assert::AreEqual(1, readGradeLine(fPtr, &id, &assignCount, assign, &testCount, tests));
			Assert::AreEqual(1, readGradeLine(fPtr, &id, &assignCount, assign, &testCount, tests));
			Assert::AreEqual(0, readGradeLine(fPtr, &id, &assignCount, assign, &testCount, tests));
			fclose(fPtr);
		}

		TEST_METHOD(OldBrokenFormat_LineNotRead)
		{
			// Numbers stuck together (90101) cannot be read as a grade line
			FILE* fPtr = NULL;
			int id = 0;
			int assignCount = 0;
			int testCount = 0;
			float assign[MAX_GRADES];
			float tests[MAX_GRADES];

			createGradeFileWithText("101 2 80 90101 0\n");
			fopen_s(&fPtr, GRADE_TEST_FILE, "r");

			int result = readGradeLine(fPtr, &id, &assignCount, assign, &testCount, tests);
			fclose(fPtr);

			Assert::AreEqual(0, result);
		}

		TEST_METHOD(TooManyGrades_LineNotRead)
		{
			FILE* fPtr = NULL;
			int id = 0;
			int assignCount = 0;
			int testCount = 0;
			float assign[MAX_GRADES];
			float tests[MAX_GRADES];

			createGradeFileWithText("101 21\n");
			fopen_s(&fPtr, GRADE_TEST_FILE, "r");

			int result = readGradeLine(fPtr, &id, &assignCount, assign, &testCount, tests);
			fclose(fPtr);

			Assert::AreEqual(0, result);
		}

		TEST_METHOD(EmptyFile_NothingRead)
		{
			FILE* fPtr = NULL;
			int id = 0;
			int assignCount = 0;
			int testCount = 0;
			float assign[MAX_GRADES];
			float tests[MAX_GRADES];

			createGradeFileWithText("");
			fopen_s(&fPtr, GRADE_TEST_FILE, "r");

			int result = readGradeLine(fPtr, &id, &assignCount, assign, &testCount, tests);
			fclose(fPtr);

			Assert::AreEqual(0, result);
		}

		TEST_METHOD(UpdateOneGrade_OnlyThatGradeChanges)
		{
			// Same steps as updateStudentGrade: read a line, change one grade, write the line back, read it again.
			FILE* fPtr = NULL;
			int id = 0;
			int assignCount = 0;
			int testCount = 0;
			float assign[MAX_GRADES];
			float tests[MAX_GRADES];

			createGradeFileWithText("101 2 80.00 90.00 101 1 70.00\n");

			fopen_s(&fPtr, GRADE_TEST_FILE, "r");
			readGradeLine(fPtr, &id, &assignCount, assign, &testCount, tests);
			fclose(fPtr);

			assign[1] = 95.0f;

			fopen_s(&fPtr, GRADE_TEST_FILE, "w");
			writeGradeLine(fPtr, id, assignCount, assign, testCount, tests);
			fclose(fPtr);

			fopen_s(&fPtr, GRADE_TEST_FILE, "r");
			int result = readGradeLine(fPtr, &id, &assignCount, assign, &testCount, tests);
			fclose(fPtr);

			Assert::AreEqual(1, result);
			Assert::AreEqual(80.0f, assign[0], 0.01f);
			Assert::AreEqual(95.0f, assign[1], 0.01f);
			Assert::AreEqual(70.0f, tests[0], 0.01f);
		}
	};

	//Loading all students
	// displayAllStudents only prints, so these tests check loadStudents, which gives it the list of students.

	TEST_CLASS(LoadStudentsTests)
	{
	public:

		TEST_METHOD(ThreeStudents_AllLoaded)
		{
			struct Student list[MAX_STUDENTS];
			int complete = 0;
			createStudentFile();

			int count = loadStudents(list, MAX_STUDENTS, &complete);

			Assert::AreEqual(3, count);
			Assert::AreEqual(1, complete);
			Assert::AreEqual(101, list[0].studentID);
			Assert::AreEqual(0, strcmp(list[2].lastName, "Lopez"));
		}

		TEST_METHOD(EmptyFile_ZeroStudents)
		{
			struct Student list[MAX_STUDENTS];
			int complete = 0;
			FILE* filePtr = NULL;

			fopen_s(&filePtr, "students.txt", "w");
			fclose(filePtr);

			int count = loadStudents(list, MAX_STUDENTS, &complete);

			Assert::AreEqual(0, count);
			Assert::AreEqual(1, complete);
		}

		TEST_METHOD(FileMissing_MinusOne)
		{
			struct Student list[MAX_STUDENTS];
			int complete = 0;
			remove("students.txt");

			Assert::AreEqual(-1, loadStudents(list, MAX_STUDENTS, &complete));
		}

		TEST_METHOD(BadLine_StopsEarlyAndNotComplete)
		{
			struct Student list[MAX_STUDENTS];
			int complete = 1;
			createBadStudentFile();

			int count = loadStudents(list, MAX_STUDENTS, &complete);

			Assert::AreEqual(1, count);
			Assert::AreEqual(0, complete);
		}

		TEST_METHOD(SaveThenLoad_SameStudents)
		{
			struct Student list[MAX_STUDENTS];
			struct Student saved[2];
			int complete = 0;

			saved[0].studentID = 201;
			strcpy_s(saved[0].firstName, sizeof(saved[0].firstName), "Eva");
			strcpy_s(saved[0].lastName, sizeof(saved[0].lastName), "Green");
			saved[1].studentID = 202;
			strcpy_s(saved[1].firstName, sizeof(saved[1].firstName), "Tom");
			strcpy_s(saved[1].lastName, sizeof(saved[1].lastName), "Brown");

			Assert::AreEqual(1, saveStudents(saved, 2));

			int count = loadStudents(list, MAX_STUDENTS, &complete);

			Assert::AreEqual(2, count);
			Assert::AreEqual(202, list[1].studentID);
			Assert::AreEqual(0, strcmp(list[1].firstName, "Tom"));
		}
	};

	//test cases given by Dubem #1 to #7: course code

	TEST_CLASS(CourseCodeTests)
	{
	public:

		TEST_METHOD(Test01_ValidCode)
		{
			Assert::AreEqual(1, isValidCourseCode("PROG71990"));
		}

		TEST_METHOD(Test02_LowerCaseValid_StoredAsCapitals)
		{
			char code[20] = "prog71990";

			Assert::AreEqual(1, isValidCourseCode(code));
			normalizeCourseCode(code);
			Assert::AreEqual(0, strcmp(code, "PROG71990"));
		}

		TEST_METHOD(Test03_TooShort_Invalid)
		{
			Assert::AreEqual(0, isValidCourseCode("CS1"));
		}

		TEST_METHOD(Test04_TooLong_Invalid)
		{
			Assert::AreEqual(0, isValidCourseCode("PROG719901234"));
		}

		TEST_METHOD(Test05_Space_Invalid)
		{
			Assert::AreEqual(0, isValidCourseCode("PROG 7199"));
		}

		TEST_METHOD(Test06_Symbol_Invalid)
		{
			Assert::AreEqual(0, isValidCourseCode("PROG-7199"));
		}

		TEST_METHOD(Test07_Empty_Invalid)
		{
			Assert::AreEqual(0, isValidCourseCode(""));
		}
	};

	//test cases given by Dubem #8 to #12: student ID

	TEST_CLASS(StudentIdValidationTests)
	{
	public:

		TEST_METHOD(Test08_LowestId_Valid)
		{
			Assert::AreEqual(1, isValidStudentId(1));
		}

		TEST_METHOD(Test09_HighestId_Valid)
		{
			Assert::AreEqual(1, isValidStudentId(9999999));
		}

		TEST_METHOD(Test10_Zero_Invalid)
		{
			Assert::AreEqual(0, isValidStudentId(0));
		}

		TEST_METHOD(Test11_OneAboveHighest_Invalid)
		{
			Assert::AreEqual(0, isValidStudentId(10000000));
		}

		TEST_METHOD(Test12_Negative_Invalid)
		{
			Assert::AreEqual(0, isValidStudentId(-5));
		}
	};

	//test cases given by Dubem #13 to #16: names

	TEST_CLASS(NameValidationTests)
	{
	public:

		TEST_METHOD(Test13_Hyphen_Valid)
		{
			Assert::AreEqual(1, isValidName("Mary-Jane"));
		}

		TEST_METHOD(Test14_Apostrophe_Valid)
		{
			Assert::AreEqual(1, isValidName("O'Brien"));
		}

		TEST_METHOD(Test15_Digit_Invalid)
		{
			Assert::AreEqual(0, isValidName("Anne2"));
		}

		TEST_METHOD(Test16_Empty_Invalid)
		{
			Assert::AreEqual(0, isValidName(""));
		}

	};

	//Add Student function tests 

	TEST_CLASS(AddStudentsTests)
	{
		public:
		TEST_METHOD(AddValidStudent_added)
		{
			struct Student found;
			createStudentFile(); //Starts with 101, 102, 103

			setInput("104\nCharlisle\nCullen\n");
			addStudent();

			//Checks if the correct amount of lines exist in students.txt (the file started with 3).
			Assert::AreEqual(4, countLines());
			//Checks if the student ID has been added to the file.
			Assert::AreEqual(1, findStudentById(104, &found));
			//Checks if the name of the student was added to the file.
			Assert::AreEqual(0, strcmp(found.firstName, "Charlisle"));
			//Checks if the last name of the student was added to the file.
			Assert::AreEqual(0, strcmp(found.lastName, "Cullen"));
		}

		TEST_METHOD(RejectDuplicateIdCheck_RejectedAndValidIdAdded)
		{
			struct Student found;
			createStudentFile();

			setInput("101\n104\nKaz\nBrekker\n");
			addStudent();

			//Verifies that only the valid student was added 
			Assert::AreEqual(4, countLines());
			//Verifies that the student is still sarah 
			findStudentById(101, &found);
			Assert::AreEqual(0, strcmp(found.firstName, "Sarah"));
			//Creates a new valid ID for the new student, Kaz 
			Assert::AreEqual(1, findStudentById(104, &found));
		}

		TEST_METHOD(RejectMixedInputId_RejectedAndValidIdAdded)
		{
			struct Student found;
			createStudentFile();

			setInput("12abc\n104\nMatthias\nHelvar\n");
			addStudent();

			//Checks that no new lines are added 
			Assert::AreEqual(4, countLines());
			//Checks that the number 12 ID was not added 
			Assert::AreEqual(0, findStudentById(12, &found));
			//Checks if the valid ID was saved 
			Assert::AreEqual(1, findStudentById(104, &found));
		}

		TEST_METHOD(BoundaryValueCheckZeroId_RejectedAndValidIdAdded)
		{
			struct Student found;
			createStudentFile();

			setInput("0\n104\nNina\nZenik\n");
			addStudent();

			//Checks that only the valid student was added 
			Assert::AreEqual(4, countLines());
			//Verifies that ID 0 was never saved 
			Assert::AreEqual(0, findStudentById(0, &found));
		}

		// EXPECTED TO FAIL until leftover input is handled:
		// "5005 extra" should be rejected, not saved as ID 5005 with first name "extra"
		TEST_METHOD(IdWithExtraText_Rejected)
		{
			struct Student found;
			createStudentFile();

			setInput("5005 extra\n104\nJesper\nFahey\n");
			addStudent();

			//Verifies that student iwht id 5005 has not been added 
			Assert::AreEqual(0, findStudentById(5005, &found));
		}
	};

	
}
// Testing student grade registration
TEST_CLASS(StudentGradeRegistrationTests)
{
public:

	// Tests whether valid grades are accepted
	TEST_METHOD(Test_17_ValidGrade_Accepted)
	{
		Assert::AreEqual(1, isValidGrade(80.0f));
		Assert::AreEqual(1, isValidGrade(50.0f));
		Assert::AreEqual(1, isValidGrade(100.0f));
		Assert::AreEqual(1, isValidGrade(0.0f));
	}

	// Tests whether grades below zero are rejected
	TEST_METHOD(Test_18_NegativeGrade_Rejected)
	{
		Assert::AreEqual(0, isValidGrade(-5.0f));
	}

	// Tests whether grades above 100 are rejected
	TEST_METHOD(Test_19_GradeAbove100_Rejected)
	{
		Assert::AreEqual(0, isValidGrade(105.0f));
	}

	// Tests whether assignment and test grades are saved correctly
	TEST_METHOD(Test_20_RegisteredGrades_SavedCorrectly)
	{
		FILE* fPtr = NULL;

		float assignmentGrades[] = { 80.0f, 90.0f };
		float testGrades[] = { 70.0f, 85.0f };

		int id;
		int assignCount;
		int testCount;

		float assign[MAX_GRADES];
		float tests[MAX_GRADES];

		// Opens the grade test file for writing
		if (fopen_s(&fPtr, GRADE_TEST_FILE, "w") != 0 || fPtr == NULL)
		{
			Assert::Fail(L"Unable to open grade test file.");
			return;
		}

		// Writes the student grades into the file
		writeGradeLine(fPtr, 101, 2, assignmentGrades,
			2, testGrades);

		fclose(fPtr);

		fopen_s(&fPtr, GRADE_TEST_FILE, "r");

		int result = readGradeLine(fPtr, &id, &assignCount,
			assign, &testCount, tests);

		fclose(fPtr);

		Assert::AreEqual(1, result);
		Assert::AreEqual(101, id);
		Assert::AreEqual(2, assignCount);
		Assert::AreEqual(2, testCount);

		Assert::AreEqual(80.0f, assign[0], 0.01f);
		Assert::AreEqual(90.0f, assign[1], 0.01f);

		Assert::AreEqual(70.0f, tests[0], 0.01f);
		Assert::AreEqual(85.0f, tests[1], 0.01f);
	}
};

	//Remove student

	TEST_CLASS(RemoveStudentTests)
	{
	public:

		TEST_METHOD(MiddleStudent_Removed)
		{
			struct Student found;
			createStudentFile();

			setInput("1\n102\n");
			removeStudent();

			//There are three students originally so if one is removed there would be 2 lines 
			Assert::AreEqual(2, countLines());
			//Verifies that studentID 102 is no longer in the file 
			Assert::AreEqual(0, findStudentById(102, &found));
			//Verifies that student ids 101 and 103 are still there 
			Assert::AreEqual(1, findStudentById(101, &found));
			Assert::AreEqual(1, findStudentById(103, &found));
		}

		TEST_METHOD(FirstStudent_Removed)
		{
			struct Student found;
			createStudentFile();

			setInput("1\n101\n");
			removeStudent();

			//Verfies the number of lines went down 1 
			Assert::AreEqual(2, countLines());
			//Verifies that student ID 101 is gone 
			Assert::AreEqual(0, findStudentById(101, &found));
		}

		TEST_METHOD(LastStudent_Removed)
		{
			struct Student found;
			createStudentFile();

			setInput("1\n103\n");
			removeStudent();

			//Verfies the number of lines went down 1
			Assert::AreEqual(2, countLines());
			//Verfiies that student ID 103 is gone 
			Assert::AreEqual(0, findStudentById(103, &found));
		}

		TEST_METHOD(OnlyStudent_FileEmptyAfter)
		{
			struct Student only[1];

			//Adds a onne-student list to create a file with only one student instead of the usual three 
			only[0].studentID = 400;
			strcpy_s(only[0].firstName, sizeof(only[0].firstName), "Inej");
			strcpy_s(only[0].lastName, sizeof(only[0].lastName), "Ghafa");
			saveStudents(only, 1);

			setInput("1\n400\n");
			removeStudent();

			//Checks that there are zero added lines since the student was removed 
			Assert::AreEqual(0, countLines());
		}

		TEST_METHOD(RemoveStudentCanceled_FileUnchanged)
		{
			createStudentFile();

			setInput("2\n");
			removeStudent();

			//Checks there are still 3 entries since no student was removed 
			Assert::AreEqual(3, countLines());
		}

		TEST_METHOD(UnaddedStudentRemovalAttempt_AndRemovalOfActualStudent)
		{
			struct Student found;
			createStudentFile();

			setInput("1\n999\n1\n101\n");
			removeStudent();

			//Checks that there are only two entries since a real student was removed 
			Assert::AreEqual(2, countLines());
			//Checks that 101 was removed 
			Assert::AreEqual(0, findStudentById(101, &found));
		}

		TEST_METHOD(InvalidMenuOption_ThenCancel)
		{
			createStudentFile();

			setInput("abc\n2\n");
			removeStudent();

			//Checks if there are 3 entries since nothing was removed 
			Assert::AreEqual(3, countLines());
		}

		TEST_METHOD(FileMissing_NothingRemoved)
		{
			remove("students.txt");

			setInput("1\n101\n");
			removeStudent();

			//countLInes returns -1 returns when the file can't be opened 
			Assert::AreEqual(-1, countLines());
		}

		// EXPECTED TO FAIL until searchID is no longer used before it is set.
		// The extra "2" lines stop the test from looping forever if the bug triggers.
		TEST_METHOD(InvalidId_ThenValidIdRemoved)
		{
			struct Student found;
			createStudentFile();
			//User enters letters originally for the ID, then a valid ID is entered 
			setInput("1\nabc\n102\n2\n2\n2\n");
			removeStudent();

			//Checks that there are only 2 entries since one student was remoeved
			Assert::AreEqual(2, countLines());
			//Checks that student ID 102 has been removed from the file. 
			Assert::AreEqual(0, findStudentById(102, &found));
		}
	};

}