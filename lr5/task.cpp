#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>

using namespace std;

// -------------------- 1. Просмотр файла --------------------
void showFile() {
    string filename;
    cout << u8"Введите имя файла для просмотра: ";
    cin >> filename;

    ifstream fin(filename);
    if (!fin) {
        cout << u8"Ошибка открытия файла.\n";
        return;
    }

    cout << u8"\nСодержимое файла:\n\n";
    string line;
    while (getline(fin, line)) {
        cout << line << endl;
    }

    fin.close();
}

// -------------------- Проверка на гласную --------------------
bool isVowel(char c) {
    char lower = tolower((unsigned char)c);
    return lower == 'a' || lower == 'e' || lower == 'i' ||
           lower == 'o' || lower == 'u' || lower == 'y' ||
           lower == 'а' || lower == 'е' || lower == 'ё' ||
           lower == 'и' || lower == 'о' || lower == 'у' ||
           lower == 'ы' || lower == 'э' || lower == 'ю' ||
           lower == 'я';
}

// -------------------- 2. Удаление гласных --------------------
void removeVowels() {
    string inFile, outFile;
    cout << u8"Введите исходный файл: ";
    cin >> inFile;
    cout << u8"Введите выходной файл: ";
    cin >> outFile;

    ifstream fin(inFile);
    ofstream fout(outFile);

    if (!fin || !fout) {
        cout << u8"Ошибка открытия файла.\n";
        return;
    }

    char ch;
    while (fin.get(ch)) {
        if (!isVowel(ch)) {
            fout << ch;
        }
    }

    fin.close();
    fout.close();

    cout << u8"Гласные удалены. Результат записан в файл " << outFile << endl;
}

// -------------------- 3. Поиск слова --------------------
void findWord() {
    string filename, word;
    cout << u8"Введите имя файла: ";
    cin >> filename;
    cout << u8"Введите слово для поиска: ";
    cin >> word;

    ifstream fin(filename);
    if (!fin) {
        cout << u8"Ошибка открытия файла.\n";
        return;
    }

    string line;
    int lineNumber = 0;
    bool found = false;

    while (getline(fin, line)) {
        lineNumber++;
        size_t pos = line.find(word);
        if (pos != string::npos) {
            cout << u8"Слово найдено в строке " << lineNumber
                 << u8", позиция " << pos + 1 << endl;
            found = true;
        }
    }

    if (!found) {
        cout << u8"Слово не найдено.\n";
    }

    fin.close();
}

// -------------------- 4. Разбиение на страницы --------------------
void paginateFile() {
    string inFile, outFile;
    cout << u8"Введите исходный файл: ";
    cin >> inFile;
    cout << u8"Введите выходной файл: ";
    cin >> outFile;

    ifstream fin(inFile);
    ofstream fout(outFile);

    if (!fin || !fout) {
        cout << u8"Ошибка открытия файла.\n";
        return;
    }

    string line;
    int lineCount = 0;
    int pageNumber = 1;

    fout << u8"--- Страница " << pageNumber << u8" ---" << endl;

    while (getline(fin, line)) {
        fout << line << endl;
        lineCount++;

        if (lineCount == 34) {
            pageNumber++;
            fout << '\f';
            fout << endl << u8"--- Страница " << pageNumber << u8" ---" << endl;
            lineCount = 0;
        }
    }

    fin.close();
    fout.close();

    cout << u8"Файл разбит на страницы. Результат записан в " << outFile << endl;
}

// -------------------- 5. Шифрование файла --------------------
// key = код первого символа файла
// каждый следующий символ xor с key
void encryptFile() {
    string inFile, outFile;
    cout << u8"Введите исходный файл: ";
    cin >> inFile;
    cout << u8"Введите выходной файл: ";
    cin >> outFile;

    ifstream fin(inFile, ios::binary);
    ofstream fout(outFile, ios::binary);

    if (!fin || !fout) {
        cout << u8"Ошибка открытия файла.\n";
        return;
    }

    char firstChar;
    if (!fin.get(firstChar)) {
        cout << u8"Файл пустой.\n";
        return;
    }

    unsigned char key = static_cast<unsigned char>(firstChar);

    fout.put(firstChar);

    char ch;
    while (fin.get(ch)) {
        unsigned char encrypted = static_cast<unsigned char>(ch) ^ key;
        fout.put(static_cast<char>(encrypted));
    }

    fin.close();
    fout.close();

    cout << u8"Шифрование завершено. Результат записан в " << outFile << endl;
}

// -------------------- 6. Копирование файла --------------------
void copyFile() {
    string inFile, outFile;
    cout << u8"Введите исходный файл: ";
    cin >> inFile;
    cout << u8"Введите выходной файл: ";
    cin >> outFile;

    ifstream fin(inFile, ios::binary);
    ofstream fout(outFile, ios::binary);

    if (!fin || !fout) {
        cout << u8"Ошибка открытия файла.\n";
        return;
    }

    char ch;
    while (fin.get(ch)) {
        fout.put(ch);
    }

    fin.close();
    fout.close();

    cout << u8"Файл успешно скопирован.\n";
}

// -------------------- Главное меню --------------------
int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int choice;

    do {
        cout << u8"\n========== Лабораторная работа 5 ==========\n";
        cout << u8"1. Просмотр файла\n";
        cout << u8"2. Удаление гласных из текста\n";
        cout << u8"3. Поиск слова в файле\n";
        cout << u8"4. Разбиение текста на страницы\n";
        cout << u8"5. Шифрование файла\n";
        cout << u8"6. Копирование файла\n";
        cout << u8"0. Выход\n";
        cout << u8"Ваш выбор: ";
        cin >> choice;

        switch (choice) {
            case 1: showFile(); break;
            case 2: removeVowels(); break;
            case 3: findWord(); break;
            case 4: paginateFile(); break;
            case 5: encryptFile(); break;
            case 6: copyFile(); break;
            case 0: cout << u8"Выход из программы.\n"; break;
            default: cout << u8"Неверный пункт меню.\n";
        }

    } while (choice != 0);

    return 0;
}