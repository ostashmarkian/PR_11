// UnitTest11_1_C.cpp - unit-тести до Lab_11_1_C (Visual Studio: Native Unit Test Project)
#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <string>

#define UNIT_TEST                     // щоб не підключати main() з програми
#include "../Lab_11_1_C/Lab_11_1_C.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest111C
{
    TEST_CLASS(UnitTest111C)
    {
        // створює тестовий текстовий файл із заданим вмістом
        void MakeFile(const char* fname, const string& text)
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

        TEST_METHOD(TestLongLine)
        {   // рядок довший за буфер MAX_LINE: 1500 символів '+' та '=' в кінці
            MakeFile("t_test.txt", string(1500, '+') + "=\n-\n");
            Assert::AreEqual(1502, CountSymbols("t_test.txt"));
        }

        TEST_METHOD(TestCountInLine)
        {
            Assert::AreEqual(3, CountInLine("a+b-c=d"));
            Assert::AreEqual(0, CountInLine(""));
            Assert::IsFalse(IsSought('\0'));
        }
    };
}
