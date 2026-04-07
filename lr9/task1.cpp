#include <iostream>
using namespace std;

// Шаблон сортировки (пузырьком)
template <class T>
void Sort(T array[], size_t size) {
    for (size_t i = 0; i < size - 1; ++i) {
        for (size_t j = size - 1; i < j; --j) {
            if (array[i] > array[j]) {
                T tmp = array[i];
                array[i] = array[j];
                array[j] = tmp;
            }
        }
    }
}

// Класс Money
class Money {
    long dollars;
    int cents;
public:
    Money() : dollars(0), cents(0) {}
    Money(long d, int c) : dollars(d), cents(c) {}

    // Перегрузка оператора сравнения "больше"
    bool operator>(const Money& other) const {
        return (dollars > other.dollars) ||
               (dollars == other.dollars && cents > other.cents);
    }

    // Дружественная функция вывода
    friend ostream& operator<<(ostream& os, const Money& m);
};

ostream& operator<<(ostream& os, const Money& m) {
    os << "$" << m.dollars << "." << (m.cents < 10 ? "0" : "") << m.cents;
    return os;
}

int main() {
    Money arr[] = { Money(19,10), Money(99,99), Money(99,95), Money(19,95) };
    size_t n = sizeof(arr) / sizeof(arr[0]);

    cout << "Original array:\n";
    for (size_t i = 0; i < n; ++i)
        cout << "arr[" << i << "] = " << arr[i] << endl;

    Sort(arr, n);

    cout << "\nSorted array:\n";
    for (size_t i = 0; i < n; ++i)
        cout << "arr[" << i << "] = " << arr[i] << endl;

    return 0;
}