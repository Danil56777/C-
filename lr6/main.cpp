#include <iostream>
#include <windows.h>
using namespace std;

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

    static void myStrCat(char* dest, const char* src) {
        int i = myStrLen(dest);
        int j = 0;
        while (src[j] != '\0') {
            dest[i] = src[j];
            i++;
            j++;
        }
        dest[i] = '\0';
    }

    static int myStrCmp(const char* s1, const char* s2) {
        int i = 0;
        while (s1[i] != '\0' && s2[i] != '\0') {
            if (s1[i] != s2[i]) return s1[i] - s2[i];
            i++;
        }
        return s1[i] - s2[i];
    }

public:
    Stroka() {
        capacity = 80;
        str = new char[capacity];
        str[0] = '\0';
    }

    Stroka(const char* s) {
        int len = myStrLen(s);
        capacity = len + 1;
        str = new char[capacity];
        myStrCpy(str, s);
    }

    Stroka(const Stroka& other) {
        capacity = other.capacity;
        str = new char[capacity];
        myStrCpy(str, other.str);
    }

    Stroka(int size) {
        if (size <= 0) size = 1;
        capacity = size;
        str = new char[capacity];
        str[0] = '\0';
    }

    ~Stroka() {
        delete[] str;
    }

    Stroka& operator=(const Stroka& other) {
        if (this != &other) {
            delete[] str;
            capacity = other.capacity;
            str = new char[capacity];
            myStrCpy(str, other.str);
        }
        return *this;
    }

    Stroka operator+(const Stroka& other) const {
        int newLen = myStrLen(str) + myStrLen(other.str) + 1;
        Stroka temp(newLen);
        myStrCpy(temp.str, str);
        myStrCat(temp.str, other.str);
        return temp;
    }

    bool operator==(const Stroka& other) const {
        return myStrCmp(str, other.str) == 0;
    }

    int dlina() const {
        return myStrLen(str);
    }

    void vvod() {
        cout << "Введите строку: ";
        cin.getline(str, capacity);
        if (str[0] == '\0') cin.getline(str, capacity);
    }

    void vyvod() const {
        cout << str;
    }
};

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    Stroka s1("Privet");
    Stroka s2(" mir");
    Stroka s3;
    Stroka s4(s1);
    Stroka s5(100);

    cout << "Строка s1: ";
    s1.vyvod();
    cout << endl;

    cout << "Строка s2: ";
    s2.vyvod();
    cout << endl;

    cout << "Копия s1 в s4: ";
    s4.vyvod();
    cout << endl;

    s3 = s1 + s2;
    cout << "Результат s3 = s1 + s2: ";
    s3.vyvod();
    cout << endl;

    cout << "Длина строки s3: " << s3.dlina() << endl;

    if (s1 == s4)
        cout << "Строки s1 и s4 равны" << endl;
    else
        cout << "Строки s1 и s4 не равны" << endl;

    cout << endl;
    cout << "Работа с вводом строки в объект s5" << endl;
    s5.vvod();

    cout << "Вы ввели: ";
    s5.vyvod();
    cout << endl;

    cout << "Длина введённой строки: " << s5.dlina() << endl;

    return 0;
}