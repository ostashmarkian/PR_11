// Lab_11_1_C++.cpp
// Лабораторна робота № 11.1. Пошук символів у текстовому файлі
// Варіант 22. Версія С++ (рядки - клас string)
// Дано текстовий файл t.
// Підрахувати загальне число входжень символів "+", "-", "=" у цей файл.

#include <iostream>
#include <fstream>
#include <string>
#ifdef _WIN32
#include <Windows.h>                 // забезпечення відображення кирилиці
#endif

using namespace std;

bool FileExists(const string& fname);
void PrintTXT(const string& fname);
bool IsSought(const char c);
int  CountInLine(const string& s);
int  CountSymbols(const string& fname);

#ifndef UNIT_TEST
int main()
{
#ifdef _WIN32                         // забезпечення відображення кирилиці:
    SetConsoleCP(1251);               // встановлення сторінки win-cp1251 в потік вводу
    SetConsoleOutputCP(1251);         // встановлення сторінки win-cp1251 в потік виводу
#endif

    string fname;                     // ім'я файлу - рядок мови С++
    cout << "Введіть ім'я текстового файлу: ";
    getline(cin, fname);

    if (!FileExists(fname))
    {
        cerr << "Помилка! Файл \"" << fname << "\" не знайдено." << endl;
        return 1;
    }

    cout << endl << "Вміст файлу \"" << fname << "\":" << endl;
    PrintTXT(fname);

    int k = CountSymbols(fname);
    cout << "Загальна кількість символів '+', '-', '=' у файлі: " << k << endl;

    return 0;
}
#endif

// перевіряє, чи існує файл (чи вдається відкрити його для зчитування)
bool FileExists(const string& fname)
{
    ifstream fin(fname);
    return !fin.fail();
}

// виведення вмісту текстового файлу на екран
void PrintTXT(const string& fname)
{
    ifstream fin(fname);              // відкрили файл для зчитування
    string s;                         // прочитаний рядок
    cout << "----------------------------------------" << endl;
    while (getline(fin, s))           // поки можна прочитати рядок
        cout << s << endl;            // виводимо його на екран
    cout << "----------------------------------------" << endl;
}

// чи є символ c одним із шуканих: '+', '-', '='
bool IsSought(const char c)
{
    return c == '+' || c == '-' || c == '=';
}

// повертає кількість символів '+', '-', '=' у рядку s
int CountInLine(const string& s)
{
    int k = 0;
    for (size_t i = 0; i < s.length(); i++)   // довжину рядка дає метод length()
        if (IsSought(s[i]))
            k++;
    return k;
}

// повертає загальну кількість входжень символів '+', '-', '=' у файл
int CountSymbols(const string& fname)
{
    ifstream fin(fname);              // відкрили файл для зчитування
    string s;                         // прочитаний рядок (довжина не обмежена)
    int k = 0;                        // кількість знайдених символів
    while (getline(fin, s))           // поки можна прочитати рядок
        k += CountInLine(s);          // додаємо кількість шуканих символів у ньому
    return k;                         // файл закриється автоматично
}
