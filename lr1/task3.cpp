#include <iostream>
using namespace std;

void obmen1(int a, int b);
void obmen2(int *a, int *b);
void obmen3(int &a, int &b);

int main()
{
    int a = 2, b = 5;

    cout << "Before swap: a=" << a << " b=" << b << endl;

    obmen1(a, b);
    cout << "After swap1: a=" << a << " b=" << b << endl;

    obmen2(&a, &b);
    cout << "After swap2: a=" << a << " b=" << b << endl;

    obmen3(a, b);
    cout << "After swap3: a=" << a << " b=" << b << endl;

    return 0;
}

void obmen1(int a, int b)
{
    int temp = a;
    a = b;
    b = temp;
}

void obmen2(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void obmen3(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;
}