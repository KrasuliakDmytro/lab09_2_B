#include "pch.h"
#include "CppUnitTest.h"
#include "../lr09_2_B/lr09_2_B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestGetAverage)
		{
			Student s;
			s.physics = 90;
			s.math = 80;
			s.programming = 70; // union: для Комп'ютерних наук

			double avg = GetAverage(s);
			Assert::AreEqual(80.0, avg, 0.01); // середній = (90+80+70)/3
		}

		TEST_METHOD(TestSortStudents)
		{
			Student students[2];

			students[0].surname = "Бойко";
			students[0].course = 2;
			students[0].physics = 70;
			students[0].math = 75;
			students[0].pedagogy = 80; // union

			students[1].surname = "Іваненко";
			students[1].course = 1;
			students[1].physics = 90;
			students[1].math = 85;
			students[1].programming = 95;

			SortStudents(students, 2);

			// після сортування першим має бути Іваненко
			Assert::AreEqual(string("Іваненко"), students[0].surname);
			Assert::AreEqual(string("Бойко"), students[1].surname);
		}

		TEST_METHOD(TestBuildIndexArray)
		{
			Student students[2];

			students[0].surname = "Бойко";
			students[0].course = 2;
			students[0].physics = 70;
			students[0].math = 75;
			students[0].pedagogy = 80;

			students[1].surname = "Іваненко";
			students[1].course = 1;
			students[1].physics = 90;
			students[1].math = 85;
			students[1].programming = 95;

			int index[2];
			BuildIndexArray(students, 2, index);

			Assert::AreEqual(0, index[0]);
			Assert::AreEqual(1, index[1]);
		}

		TEST_METHOD(TestBinarySearch)
		{
			Student students[2];

			students[0].surname = "Бойко";
			students[0].course = 2;
			students[0].physics = 70;
			students[0].math = 75;
			students[0].pedagogy = 80;

			students[1].surname = "Іваненко";
			students[1].course = 1;
			students[1].physics = 90;
			students[1].math = 85;
			students[1].programming = 95;

			int index[2];
			BuildIndexArray(students, 2, index);

			// шукаємо Іваненко
			int pos = BinarySearch(students, index, 2, "Іваненко", 1, GetAverage(students[1]));
			Assert::AreEqual(1, pos);

			// шукаємо неіснуючого студента
			int pos2 = BinarySearch(students, index, 2, "Петренко", 3, 80.0);
			Assert::AreEqual(-1, pos2);
		}
	};
}
