#include <iostream>
#include <fstream>
#include <windows.h>
using namespace std;

// -------------------- КЛАСС STROKA --------------------
class Stroka {
private:
    char* str;
    int capacity;

    static int myStrLen(const char* s) {
        int len = 0;
        while (s[len] != '\0') len++;
        return len;
    }

    static void myStrCpy(char* dest, const char* src) {
        int i = 0;
        while (src[i] != '\0') {
            dest[i] = src[i];
            i++;
        }
        dest[i] = '\0';
    }

public:
    Stroka(int size = 100) {
        capacity = size;
        str = new char[capacity];
        str[0] = '\0';
    }

    Stroka(const char* s) {
        capacity = myStrLen(s) + 1;
        str = new char[capacity];
        myStrCpy(str, s);
    }

    ~Stroka() {
        delete[] str;
    }

    // ----------- ПЕРЕГРУЗКА << -----------
    friend ostream& operator<<(ostream& out, const Stroka& s) {
        out << s.str;
        return out;
    }

    // ----------- ПЕРЕГРУЗКА >> -----------
    friend istream& operator>>(istream& in, Stroka& s) {
        in.getline(s.str, s.capacity);
        return in;
    }
};

// -------------------- ШИФРОВАНИЕ --------------------
void encryptFile() {
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    if (!fin.is_open()) {
        cout << "Ошибка открытия input.txt\n";
        return;
    }

    char ch;
    char key;

    fin.get(key);
    fout.put(key);

    while (fin.get(ch)) {
        fout.put(ch ^ key);
    }

    fin.close();
    fout.close();

    cout << "Файл зашифрован (output.txt)\n";
}

// -------------------- ПРОВЕРКА СОСТОЯНИЯ ПОТОКА --------------------
void checkStream() {
    ifstream fin("input.txt");

    if (!fin.good()) {
        cout << "Поток в плохом состоянии\n";
        return;
    }

    cout << "Чтение файла:\n";

    char ch;
    while (!fin.eof()) {
        fin.get(ch);

        if (fin.fail()) {
            fin.clear();
            break;
        }

        cout << ch;
    }

    fin.close();
}

// -------------------- MAIN --------------------
int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    // 1. Работа с объектом Stroka
    Stroka s1(100);

    cout << "Введите строку: ";
    cin >> s1;

    cout << "Вы ввели: " << s1 << endl;

    // 2. Запись в файл
    ofstream fout("text.txt");
    fout << s1;
    fout.close();

    cout << "Строка записана в text.txt\n";

    // 3. Чтение из файла
    ifstream fin("text.txt");

    Stroka s2(100);
    fin >> s2;

    cout << "Прочитано из файла: " << s2 << endl;

    fin.close();

    // 4. Шифрование
    encryptFile();

    // 5. Проверка потока
    checkStream();

    return 0;
}