#include <iostream>
using namespace std;

int power(int x, int n)
{
    int result = 1;

    for(int i = 0; i < n; i++)
        result *= x;

    return result;
}

int main()
{
    int base;

    cout << "Enter base: ";
    cin >> base;

    for(int i = 0; i <= 10; i++)
    {
        cout << base << "^" << i << " = " << power(base, i) << endl;
    }

    return 0;
}