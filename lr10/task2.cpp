
#include "task2.h"

int main() {
    SingleList<int> list;
    for (int i = 1; i <= 5; ++i) list.add(i);
    cout << "Integer list: ";
    list.print();

    list.insertAfter(3, 100);
    cout << "After inserting 100 after 3: ";
    list.print();

    list.remove(5);
    cout << "After removing 5: ";
    list.print();

    SingleList<double> dlist;
    dlist.add(1.1);
    dlist.add(2.2);
    cout << "Double list: ";
    dlist.print();

    return 0;
}