#include <stdio.h>

#define PR(x) printf("x=%u, *x=%d, &x=%u\n", x, *x, &x)

int main()
{
    int mas[] = {100, 200, 300};
    int *ptr1;
    int *ptr2;

    ptr1 = mas;
    ptr2 = &mas[2];

    PR(ptr1);

    ptr1++;
    PR(ptr1);

    PR(ptr2);

    ++ptr2;

    printf("ptr2 - ptr1 = %u\n", ptr2 - ptr1);

    return 0;
}