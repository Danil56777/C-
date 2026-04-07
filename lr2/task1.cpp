#include <iostream>
#include <iomanip>
#include <windows.h>

using namespace std;

const int N = 5;

int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    float a[N][N];
    float sum = 0;
    float minVal, maxVal;

    cout << "Введите элементы матрицы 5x5:\n";

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            cin >> a[i][j];

    cout << "\nМатрица:\n";

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cout << setw(8) << a[i][j];
        cout << endl;
    }

    minVal = a[0][0];
    maxVal = a[0][0];

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            if (a[i][j] < minVal) minVal = a[i][j];
            if (a[i][j] > maxVal) maxVal = a[i][j];
            sum += a[i][j];
        }

    cout << "\nМинимальный элемент матрицы = " << minVal << endl;
    cout << "Максимальный элемент матрицы = " << maxVal << endl;
    cout << "Среднее значение элементов матрицы = " << sum / (N * N) << endl;

    return 0;
}