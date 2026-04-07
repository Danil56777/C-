#include <iostream>
#include <cstring>
#include <windows.h>

using namespace std;

// -------------------- СВОИ ФУНКЦИИ --------------------

// 1. Длина строки
int myStrLen(const char* str) {
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

// 2. Копирование строки
void myStrCpy(char* dest, const char* src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

// 3. Сравнение строк
int myStrCmp(const char* s1, const char* s2) {
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i]) {
            return s1[i] - s2[i];
        }
        i++;
    }
    return s1[i] - s2[i];
}

// -------------------- MAIN --------------------

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    // ==================== 1. Стандартные функции ====================
    cout << u8"===== 1. Работа стандартных функций =====" << endl;

    char str1[100] = "qwerty";
    char str2[100] = "1234567890";

    cout << u8"Строка 1: " << str1 << endl;
    cout << u8"Строка 2: " << str2 << endl;

    cout << u8"Длина строки 1: " << strlen(str1) << endl;
    cout << u8"Длина строки 2: " << strlen(str2) << endl;

    char copy1[100];
    strcpy(copy1, str1);
    cout << u8"Копия строки 1: " << copy1 << endl;

    char concatStr[200] = "qwerty";
    strcat(concatStr, str2);
    cout << u8"Сцепление строк: " << concatStr << endl;

    cout << u8"Сравнение strcmp(str1, str2): " << strcmp(str1, str2) << endl;
    cout << endl;

    // ==================== 2. Свои функции ====================
    cout << u8"===== 2. Работа собственных функций =====" << endl;

    cout << u8"myStrLen(str1): " << myStrLen(str1) << endl;
    cout << u8"myStrLen(str2): " << myStrLen(str2) << endl;

    char copy2[100];
    myStrCpy(copy2, str2);
    cout << u8"myStrCpy(copy2, str2): " << copy2 << endl;

    cout << u8"myStrCmp(str1, str2): " << myStrCmp(str1, str2) << endl;
    cout << u8"myStrCmp(str1, \"qwerty\"): " << myStrCmp(str1, "qwerty") << endl;
    cout << endl;

    // ==================== 3. Динамическая память ====================
    cout << u8"===== 3. Работа с динамической памятью =====" << endl;

    char* dynStr1 = new char[100];
    char* dynStr2 = new char[100];

    myStrCpy(dynStr1, "Привет");
    myStrCpy(dynStr2, "Мир");

    cout << u8"Динамическая строка 1: " << dynStr1 << endl;
    cout << u8"Динамическая строка 2: " << dynStr2 << endl;
    cout << u8"Длина dynStr1: " << myStrLen(dynStr1) << endl;
    cout << u8"Сравнение dynStr1 и dynStr2: " << myStrCmp(dynStr1, dynStr2) << endl;

    delete[] dynStr1;
    delete[] dynStr2;

    cout << endl;

    // ==================== 4. Массив строк ====================
    cout << u8"===== 4. Массив строк =====" << endl;

    const int SIZE = 5;
    const int MAX_LEN = 50;
    char words[SIZE][MAX_LEN] = {
        "яблоко",
        "груша",
        "банан",
        "слива",
        "апельсин"
    };

    for (int i = 0; i < SIZE; i++) {
        cout << u8"Строка " << i + 1 << ": " << words[i]
             << u8", длина = " << myStrLen(words[i]) << endl;
    }

    cout << endl;
    cout << u8"Сравнение первых двух строк: " << myStrCmp(words[0], words[1]) << endl;

    char copiedWord[MAX_LEN];
    myStrCpy(copiedWord, words[2]);
    cout << u8"Копия третьей строки: " << copiedWord << endl;

    return 0;
}