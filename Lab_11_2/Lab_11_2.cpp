// Lab_11_2.cpp
// Лабораторна робота № 11.2. Пошук слів у текстовому файлі
// Варіант 22
// Дано текстовий файл t.
// Підрахувати найбільшу кількість пробілів, які розташовані поспіль.

#include <iostream>
#include <fstream>
#include <string>
#ifdef _WIN32
#include <Windows.h>                 // забезпечення відображення кирилиці
#endif

using namespace std;

bool FileExists(const char* fname);
void PrintTXT(const char* fname);
int  MaxSpaces(const char* fname);

#ifndef UNIT_TEST
int main()
{
#ifdef _WIN32                         // забезпечення відображення кирилиці:
    SetConsoleCP(1251);               // встановлення сторінки win-cp1251 в потік вводу
    SetConsoleOutputCP(1251);         // встановлення сторінки win-cp1251 в потік виводу
#endif

    string fname;                     // ім'я файлу
    cout << "Введіть ім'я текстового файлу: ";
    getline(cin, fname);

    if (!FileExists(fname.c_str()))
    {
        cerr << "Помилка! Файл \"" << fname << "\" не знайдено." << endl;
        return 1;
    }

    cout << endl << "Вміст файлу \"" << fname << "\" (пробіли позначено символом '.'):" << endl;
    PrintTXT(fname.c_str());

    int m = MaxSpaces(fname.c_str());
    cout << "Найбільша кількість пробілів, розташованих поспіль: " << m << endl;

    return 0;
}
#endif

// перевіряє, чи існує файл (чи вдається відкрити його для зчитування)
bool FileExists(const char* fname)
{
    ifstream fin(fname);
    return !fin.fail();
}

// виведення вмісту текстового файлу на екран;
// пробіли замінюються символом '.', щоб їх було видно
void PrintTXT(const char* fname)
{
    ifstream fin(fname);              // відкрили файл для зчитування
    char c;                           // прочитаний символ
    cout << "----------------------------------------" << endl;
    while (fin.get(c))                // поки можна прочитати символ
        cout << (c == ' ' ? '.' : c);
    cout << endl << "----------------------------------------" << endl;
}

// повертає найбільшу кількість пробілів, розташованих поспіль
// (символ "кінець рядка" перериває групу пробілів)
int MaxSpaces(const char* fname)
{
    ifstream fin(fname);              // відкрили файл для зчитування
    char c;                           // прочитаний символ
    int cur = 0;                      // довжина поточної групи пробілів
    int maxLen = 0;                   // довжина найбільшої групи пробілів
    while (fin.get(c))                // поки можна прочитати символ
    {                                 // (get() не пропускає пробіли, на відміну від >>)
        if (c == ' ')                 // пробіл - продовжуємо поточну групу
        {
            cur++;
            if (cur > maxLen)         // поточна група стала найбільшою
                maxLen = cur;
        }
        else                          // інший символ - група пробілів завершилася
            cur = 0;
    }
    return maxLen;
}
