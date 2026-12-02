// Lab_11_1_C.cpp
// Лабораторна робота № 11.1. Пошук символів у текстовому файлі
// Варіант 22. Версія С (літерні рядки - масиви char)
// Дано текстовий файл t.
// Підрахувати загальне число входжень символів "+", "-", "=" у цей файл.

#include <iostream>
#include <fstream>
#include <cstring>
#ifdef _WIN32
#include <Windows.h>                 // забезпечення відображення кирилиці
#endif

using namespace std;

const int MAX_NAME = 260;             // найбільша довжина імені файлу
const int MAX_LINE = 1000;            // розмір буфера для рядка файлу

bool FileExists(const char* fname);
void PrintTXT(const char* fname);
bool IsSought(const char c);
int  CountInLine(const char* s);
int  CountSymbols(const char* fname);

#ifndef UNIT_TEST
int main()
{
#ifdef _WIN32                         // забезпечення відображення кирилиці:
    SetConsoleCP(1251);               // встановлення сторінки win-cp1251 в потік вводу
    SetConsoleOutputCP(1251);         // встановлення сторінки win-cp1251 в потік виводу
#endif

    char fname[MAX_NAME];             // ім'я файлу - літерний рядок мови С
    cout << "Введіть ім'я текстового файлу: ";
    cin.getline(fname, sizeof(fname));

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
bool FileExists(const char* fname)
{
    ifstream fin(fname);
    return !fin.fail();
}

// виведення вмісту текстового файлу на екран
void PrintTXT(const char* fname)
{
    ifstream fin(fname);              // відкрили файл для зчитування
    char s[MAX_LINE];                 // прочитаний рядок
    cout << "----------------------------------------" << endl;
    while (fin.getline(s, sizeof(s))) // поки можна прочитати рядок
        cout << s << endl;            // виводимо його на екран
    cout << "----------------------------------------" << endl;
}

// чи є символ c одним із шуканих: '+', '-', '='
bool IsSought(const char c)
{
    return c != '\0' && strchr("+-=", c) != NULL;
}

// повертає кількість символів '+', '-', '=' у літерному рядку s
int CountInLine(const char* s)
{
    int k = 0;
    for (int i = 0; s[i] != '\0'; i++)    // до нуль-символу - кінця рядка
        if (IsSought(s[i]))
            k++;
    return k;
}

// повертає загальну кількість входжень символів '+', '-', '=' у файл
int CountSymbols(const char* fname)
{
    ifstream fin(fname);              // відкрили файл для зчитування
    if (!fin)                         // файл не відкрився - символів немає
        return 0;
    char s[MAX_LINE];                 // прочитаний рядок (масив символів)
    int k = 0;                        // кількість знайдених символів
    while (!fin.eof())                // поки не досягнуто кінця файлу
    {
        fin.getline(s, sizeof(s));    // читаємо рядок (або його частину)
        k += CountInLine(s);
        if (fin.fail() && !fin.eof()) // рядок довший за буфер:
            fin.clear();              // дочитаємо його залишок на наступній ітерації
    }
    return k;                         // файл закриється автоматично
}
