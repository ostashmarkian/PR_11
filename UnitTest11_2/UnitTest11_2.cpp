// UnitTest11_2.cpp - unit-тести до Lab_11_2 (Visual Studio: Native Unit Test Project)
#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>

#define UNIT_TEST                     // щоб не підключати main() з програми
#include "../Lab_11_2/Lab_11_2.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest112
{
    TEST_CLASS(UnitTest112)
    {
        // створює тестовий текстовий файл із заданим вмістом
        void MakeFile(const char* fname, const char* text)
        {
            ofstream fout(fname);
            fout << text;
        }

    public:
        TEST_METHOD(TestMaxSpaces)
        {   // групи з 1, 3 та 2 пробілів - найбільша містить 3
            MakeFile("t_test.txt", "a b   c\nd  e\n");
            Assert::AreEqual(3, MaxSpaces("t_test.txt"));
        }

        TEST_METHOD(TestSpacesAtLineEdges)
        {   // 4 пробіли на початку рядка та 2 в кінці рядка
            MakeFile("t_test.txt", "    abc  \nx y\n");
            Assert::AreEqual(4, MaxSpaces("t_test.txt"));
        }

        TEST_METHOD(TestNewLineBreaksGroup)
        {   // 2 пробіли в кінці рядка + 2 на початку наступного -
            // це дві різні групи, а не одна з 4 пробілів
            MakeFile("t_test.txt", "ab  \n  cd\n");
            Assert::AreEqual(2, MaxSpaces("t_test.txt"));
        }

        TEST_METHOD(TestNoSpaces)
        {   // у файлі немає пробілів
            MakeFile("t_test.txt", "abc\ndef\n");
            Assert::AreEqual(0, MaxSpaces("t_test.txt"));
        }
    };
}
