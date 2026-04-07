#include <iostream>
#include <windows.h>
using namespace std;

// -------------------- ВЫВОД --------------------
void print(int arr[], int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

// -------------------- КОПИРОВАНИЕ --------------------
void copyArray(int a[], int b[], int n) {
    for (int i = 0; i < n; i++)
        b[i] = a[i];
}

// -------------------- 1. МИНИ-МАКС --------------------
void minMaxSort(int arr[], int n) {
    int left = 0, right = n - 1;

    while (left < right) {
        int minI = left, maxI = left;

        for (int i = left; i <= right; i++) {
            if (arr[i] < arr[minI]) minI = i;
            if (arr[i] > arr[maxI]) maxI = i;
        }

        swap(arr[left], arr[minI]);

        if (maxI == left) maxI = minI;

        swap(arr[right], arr[maxI]);

        left++;
        right--;
    }
}

// -------------------- 2. ПУЗЫРЁК --------------------
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
}

// -------------------- 3. БЫСТРАЯ СОРТИРОВКА --------------------
int partition(int arr[], int low, int high) {
    int pivot = arr[(low + high) / 2];

    while (low <= high) {
        while (arr[low] < pivot) low++;
        while (arr[high] > pivot) high--;

        if (low <= high) {
            swap(arr[low], arr[high]);
            low++;
            high--;
        }
    }
    return low;
}

void quickSort(int arr[], int low, int high) {
    if (low >= high) return;

    int index = partition(arr, low, high);

    quickSort(arr, low, index - 1);
    quickSort(arr, index, high);
}

// -------------------- 4. ЧЁТНЫЕ ↑, НЕЧЁТНЫЕ ↓ --------------------
void evenOddSort(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {

            if (arr[i] % 2 == 0 && arr[j] % 2 == 0 && arr[i] > arr[j])
                swap(arr[i], arr[j]);

            if (arr[i] % 2 != 0 && arr[j] % 2 != 0 && arr[i] < arr[j])
                swap(arr[i], arr[j]);
        }
    }
}

// -------------------- 5. СОРТИРОВКА НА ИНТЕРВАЛЕ ↑ --------------------
void rangeSortAsc(int arr[], int n, int N1, int N2) {
    if (N1 < 0 || N2 >= n || N1 > N2) {
        cout << u8"Ошибка: неверный диапазон!" << endl;
        return;
    }

    for (int i = N1; i < N2; i++) {
        for (int j = N1; j < N2 - (i - N1); j++) {
            if (arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
        }
    }
}

// -------------------- 6. СОРТИРОВКА НА ИНТЕРВАЛЕ ↓ --------------------
void rangeSortDesc(int arr[], int n, int N1, int N2) {
    if (N1 < 0 || N2 >= n || N1 > N2) {
        cout << u8"Ошибка: неверный диапазон!" << endl;
        return;
    }

    for (int i = N1; i < N2; i++) {
        for (int j = N1; j < N2 - (i - N1); j++) {
            if (arr[j] < arr[j + 1])
                swap(arr[j], arr[j + 1]);
        }
    }
}

// -------------------- MAIN --------------------
int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    const int n = 10;
    int original[n] = {12, 5, 8, 3, 17, 4, 10, 1, 6, 9};
    int arr[n];

    cout << u8"Исходный массив: ";
    print(original, n);
    cout << endl;

    // 1. Мини-макс
    copyArray(original, arr, n);
    minMaxSort(arr, n);
    cout << u8"1) Сортировка методом мини-макса: ";
    print(arr, n);

    // 2. Пузырёк
    copyArray(original, arr, n);
    bubbleSort(arr, n);
    cout << u8"2) Сортировка методом пузырька: ";
    print(arr, n);

    // 3. Быстрая сортировка
    copyArray(original, arr, n);
    quickSort(arr, 0, n - 1);
    cout << u8"3) Быстрая сортировка: ";
    print(arr, n);

    // 4. Чётные/нечётные
    copyArray(original, arr, n);
    evenOddSort(arr, n);
    cout << u8"4) Чётные ↑, нечётные ↓: ";
    print(arr, n);

    // 5 и 6. Интервал
    int N1, N2;
    cout << u8"\nВведите N1 и N2: ";
    cin >> N1 >> N2;

    copyArray(original, arr, n);
    rangeSortAsc(arr, n, N1, N2);
    cout << u8"5) Интервал ↑: ";
    print(arr, n);

    copyArray(original, arr, n);
    rangeSortDesc(arr, n, N1, N2);
    cout << u8"6) Интервал ↓: ";
    print(arr, n);

    return 0;
}