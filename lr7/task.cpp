#include <iostream>
#include <windows.h>
#include <cstdlib>
using namespace std;

// -------------------- БАЗОВЫЙ КЛАСС --------------------
class Point {
protected:
    int x, y;

public:
    Point(int xn = 0, int yn = 0) {
        x = xn;
        y = yn;
    }

    virtual void Show() {
        cout << "Точка: (" << x << ", " << y << ")" << endl;
    }

    virtual void Hide() {
        cout << "Точка скрыта\n";
    }

    void Locate(int& X, int& Y) {
        X = x;
        Y = y;
    }

    void Fly(int cost) {
        x += (rand() % (2 * cost + 1)) - cost;
        y += (rand() % (2 * cost + 1)) - cost;
    }
};

// -------------------- КРУГ --------------------
class Krug : public Point {
protected:
    int radius;

public:
    Krug(int xn, int yn, int r) : Point(xn, yn) {
        radius = r;
    }

    void Show() override {
        cout << "Круг: центр(" << x << ", " << y << "), радиус = " << radius << endl;
    }

    void Hide() override {
        cout << "Круг скрыт\n";
    }
};

// -------------------- КОЛЬЦО --------------------
class Ring : public Krug {
private:
    int width;

public:
    Ring(int xn, int yn, int r, int w) : Krug(xn, yn, r) {
        width = w;
    }

    void Show() override {
        cout << "Кольцо: центр(" << x << ", " << y << "), радиус = "
             << radius << ", ширина = " << width << endl;
    }
};

// -------------------- MAIN --------------------
int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    srand(time(0));

    Krug k(10, 10, 5);
    Ring r(20, 20, 7, 2);

    cout << "Начальное состояние:\n";
    k.Show();
    r.Show();

    cout << "\nДвижение объектов:\n";

    for (int i = 0; i < 5; i++) {
        k.Fly(3);
        r.Fly(3);

        k.Show();
        r.Show();

        Sleep(500);
    }

    return 0;
}