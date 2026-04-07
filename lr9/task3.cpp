#include <iostream>
using namespace std;

// Шаблон класса Стек
template <class T>
class TStack {
private:
    int topIndex;        // индекс вершины
    int capacity;        // ёмкость стека
    T* data;             // массив элементов
public:
    TStack(int size = 100) : capacity(size), topIndex(0) {
        data = new T[capacity];
    }
    ~TStack() {
        delete[] data;
    }

    void push(T value) {
        if (topIndex < capacity)
            data[topIndex++] = value;
        else
            cout << "Stack overflow!\n";
    }

    T pop() {
        if (topIndex > 0)
            return data[--topIndex];
        cout << "Stack is empty!\n";
        return T();
    }

    T top() const {
        if (topIndex > 0)
            return data[topIndex - 1];
        return T();
    }

    bool isEmpty() const {
        return topIndex == 0;
    }
};

// Функция сортировки состава
void sortTrain(int input[], int n) {
    TStack<int> stack(n);
    int nextExpected = 1;          // следующий ожидаемый на выходе
    int output[100];               // массив для результата
    int outCount = 0;

    cout << "Processing cars:\n";
    for (int i = 0; i < n; ++i) {
        int current = input[i];
        cout << "Input: " << current << " -> ";

        if (current == nextExpected) {
            // сразу на выход
            output[outCount++] = current;
            cout << "direct output: " << current;
            ++nextExpected;
        } else {
            // в стек
            stack.push(current);
            cout << "push to stack: " << current;
        }

        // Выталкиваем из стека всё, что можно
        while (!stack.isEmpty() && stack.top() == nextExpected) {
            int v = stack.pop();
            output[outCount++] = v;
            cout << "; pop from stack: " << v;
            ++nextExpected;
        }
        cout << endl;
    }

    // Выталкиваем остатки стека
    while (!stack.isEmpty()) {
        int v = stack.pop();
        output[outCount++] = v;
        cout << "Pop remaining: " << v << endl;
    }

    // Вывод результата
    cout << "\nOutput sequence: ";
    for (int i = 0; i < outCount; ++i)
        cout << output[i] << " ";
    cout << endl;

    // Проверка на упорядоченность
    bool sorted = true;
    for (int i = 1; i < outCount; ++i)
        if (output[i] < output[i-1]) sorted = false;
    if (sorted)
        cout << "Success: sequence is sorted.\n";
    else
        cout << "Error: sequence is NOT sorted.\n";
}

int main() {
    // Пример состава (можно менять)
    int train[] = {3, 1, 5, 2, 4};
    int n = sizeof(train) / sizeof(train[0]);

    cout << "Input train: ";
    for (int i = 0; i < n; ++i)
        cout << train[i] << " ";
    cout << endl;

    sortTrain(train, n);
    return 0;
}