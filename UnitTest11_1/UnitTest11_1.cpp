// UnitTest11_1.cpp - unit-тести до Lab_11_1 (Visual Studio: Native Unit Test Project)
#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>

#define UNIT_TEST                     // щоб не підключати main() з програми
#include "../Lab_11_1/Lab_11_1.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest111
{
    TEST_CLASS(UnitTest111)
    {
        // створює тестовий текстовий файл із заданим вмістом
        void MakeFile(const char* fname, const char* text)
        {
            ofstream fout(fname);
            fout << text;
        }

    public:
        TEST_METHOD(TestCountSymbols)
        {   // 2 + '+', 2 + '-', 2 + '='
            MakeFile("t_test.txt", "a+b=c\nx-y=z\n5 - 3 + 1\n");
            Assert::AreEqual(6, CountSymbols("t_test.txt"));
        }

        TEST_METHOD(TestNoSymbols)
        {   // у файлі немає жодного шуканого символу
            MakeFile("t_test.txt", "Hello, world!\nabc 123\n");
            Assert::AreEqual(0, CountSymbols("t_test.txt"));
        }

        TEST_METHOD(TestEmptyFile)
        {   // порожній файл
            MakeFile("t_test.txt", "");
            Assert::AreEqual(0, CountSymbols("t_test.txt"));
        }

        TEST_METHOD(TestIsSought)
        {
            Assert::IsTrue(IsSought('+'));
            Assert::IsTrue(IsSought('-'));
            Assert::IsTrue(IsSought('='));
            Assert::IsFalse(IsSought('*'));
        }
    };
}
