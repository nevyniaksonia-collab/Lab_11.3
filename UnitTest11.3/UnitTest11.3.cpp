#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstdio>
#include "../Lab_11.3/Lab_11.3.cpp"

#define UNIT_TEST 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest
{
    TEST_CLASS(StudentSystemTests)
    {
    public:

        TEST_METHOD(Test_CheckStudent_Excellent)
        {
            Student s;
            for (int i = 0; i < 5; i++) s.grades[i] = 5;

            Assert::IsTrue(CheckStudent(s, 1));

            Assert::IsFalse(CheckStudent(s, 2));
        }

        TEST_METHOD(Test_CheckStudent_Threes)
        {
            Student s;
            s.grades[0] = 5; s.grades[1] = 4; s.grades[2] = 3; s.grades[3] = 5; s.grades[4] = 5;

            Assert::IsTrue(CheckStudent(s, 2));
           
            Assert::IsFalse(CheckStudent(s, 1));
        }

        TEST_METHOD(Test_CheckStudent_OneTwo)
        {
            Student s;
            s.grades[0] = 2; 
            s.grades[1] = 4; s.grades[2] = 4; s.grades[3] = 4; s.grades[4] = 4;

            Assert::IsTrue(CheckStudent(s, 3));
            Assert::IsFalse(CheckStudent(s, 4));
        }

        TEST_METHOD(Test_CheckStudent_Failing)
        {
            Student s;
            s.grades[0] = 2;
            s.grades[1] = 2; 
            s.grades[2] = 3; s.grades[3] = 3; s.grades[4] = 3;

            Assert::IsTrue(CheckStudent(s, 4));
           
            Assert::IsFalse(CheckStudent(s, 3));
        }
        void CreateTestFile(const string& filename)
        {
            ofstream f(filename);
            f << "Good Student 5 5 5 5 5" << endl;
            f << "Bad Student 2 2 2 3 3" << endl;
            f << "Normal Student 2 3 4 5 5" << endl;
            f.close();
        }

        TEST_METHOD(Test_DeleteFailingStudents)
        {
            string fname = "test_db.txt";
            CreateTestFile(fname);

            DeleteFailingStudents(fname);

            ifstream f(fname);
            string surname, initials;
            int grades[5];
            int count = 0;

            while (f >> surname >> initials) {
                for (int i = 0; i < 5; i++) f >> grades[i];

                Assert::AreNotEqual(string("Bad"), surname);
                count++;
            }
            f.close();

            Assert::AreEqual(2, count);

            remove(fname.c_str());
        }
    };
}
