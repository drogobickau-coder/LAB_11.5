#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstring>
#include "../LAB_11.5/lab.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest11_5
{
    TEST_CLASS(UnitTest11_5)
    {
    public:
        TEST_METHOD(TestGetMaxScoreBySpecialty)
        {
            const char* testFile = "test_univ.dat";
            ofstream fout(testFile, ios::binary);

            Record r1;
            strcpy_s(r1.instName, 50, "Inst1");
            strcpy_s(r1.city, 50, "Lviv");
            strcpy_s(r1.fac.name, 50, "Fac1");
            r1.fac.specCount = 1;
            strcpy_s(r1.fac.specialties[0], 50, "CS");
            r1.fac.passingScore = 180.5;

            Record r2;
            strcpy_s(r2.instName, 50, "Inst2");
            strcpy_s(r2.city, 50, "Kyiv");
            strcpy_s(r2.fac.name, 50, "Fac2");
            r2.fac.specCount = 1;
            strcpy_s(r2.fac.specialties[0], 50, "CS");
            r2.fac.passingScore = 195.0;

            fout.write((char*)&r1, sizeof(Record));
            fout.write((char*)&r2, sizeof(Record));
            fout.close();

            Record best;
            bool found = GetMaxScoreBySpecialty(testFile, "CS", best);

            Assert::IsTrue(found);
            Assert::AreEqual(195.0, best.fac.passingScore);
            Assert::AreEqual(0, strcmp(best.instName, "Inst2"));
        }
    };
}