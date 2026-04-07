#include <iostream>
#include <cstring>
using namespace std;

// Обобщённый шаблон для двух аргументов
template <class T>
T getmax(T a, T b) {
    return a > b ? a : b;
}

// Специализация для char* (лексикографическое сравнение)
char* getmax(char* a, char* b) {
    return strcmp(a, b) > 0 ? a : b;
}

// Шаблон для поиска максимума в массиве
template <class T>
T getmax(T arr[], size_t size) {
    T maxVal = arr[0];
    for (size_t i = 1; i < size; ++i)
        if (arr[i] > maxVal)
            maxVal = arr[i];
    return maxVal;
}

int main() {
    // Для двух целых чисел
    int x = 3, y = 5;
    cout << "max(3,5) = " << getmax(x, y) << endl;

    // Для массива целых
    int intArr[] = {3, 9, 5, 8};
    size_t intSize = sizeof(intArr) / sizeof(intArr[0]);
    cout << "max in array = " << getmax(intArr, intSize) << endl;

    // Для двух строк (специализация)
    char* s1 = (char*)"string A";
    char* s2 = (char*)"string B";
    cout << "max string = " << getmax(s1, s2) << endl;

    return 0;
}