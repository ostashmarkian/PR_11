// Lab_11_1.cpp
// Лабораторна робота № 11.1. Пошук символів у текстовому файлі
// Варіант 22
// Дано текстовий файл t.
// Підрахувати загальне число входжень символів "+", "-", "=" у цей файл.

#include <iostream>
#include <fstream>
#include <string>
#ifdef _WIN32
#include <Windows.h>                 // забезпечення відображення кирилиці
#endif

using namespace std;

bool FileExists(const char* fname);
void PrintTXT(const char* fname);
bool IsSought(const char c);
int  CountSymbols(const char* fname);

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

    cout << endl << "Вміст файлу \"" << fname << "\":" << endl;
    PrintTXT(fname.c_str());

    int k = CountSymbols(fname.c_str());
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

// повертає загальну кількість входжень символів '+', '-', '=' у файл
int CountSymbols(const char* fname)
{
    ifstream fin(fname);              // відкрили файл для зчитування
    char c;                           // прочитаний символ
    int k = 0;                        // кількість знайдених символів
    while (fin.get(c))                // поки можна прочитати символ
        if (IsSought(c))              // якщо це шуканий символ -
            k++;                      // збільшуємо лічильник
    return k;                         // файл закриється автоматично
}
