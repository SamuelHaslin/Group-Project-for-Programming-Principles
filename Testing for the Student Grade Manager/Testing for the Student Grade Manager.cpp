#include "pch.h"
#include "CppUnitTest.h"

extern "C"
{
	#include "grading.h"
}
int isValidGrade(float grade);

float calculateAverage(float grades[], int count);

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace TestingfortheStudentGradeManager
{
	TEST_CLASS(TestingfortheStudentGradeManager)
	{
	public:
		
		// Tests whether valid student grades are accepted
		TEST_METHOD(TestValidStudentGrades)
		{
			Assert::AreEqual(1, isValidGrade(85.0f));
			Assert::AreEqual(1, isValidGrade(50.0f));
			Assert::AreEqual(1, isValidGrade(0.0f));
			Assert::AreEqual(1, isValidGrade(100.0f));
		}

	};
}
