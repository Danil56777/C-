#include "task2.h"
#include <iostream>
#include <string>
#include <limits>
using namespace std;

// Структура Bus с необходимыми операторами
struct Bus {
    int number;
    string driver;
    int route;

    Bus(int n = 0, const string& d = "", int r = 0)
        : number(n), driver(d), route(r) {}

    // Оператор сравнения на равенство (по номеру)
    bool operator==(const Bus& other) const {
        return number == other.number;
    }

    // Оператор "не равно" – необходим для шаблона SingleList
    bool operator!=(const Bus& other) const {
        return number != other.number;
    }

    // Дружественный оператор вывода
    friend ostream& operator<<(ostream& os, const Bus& b) {
        os << "Bus #" << b.number << " (driver: " << b.driver
           << ", route: " << b.route << ")";
        return os;
    }
};

// Функция ввода нового автобуса с клавиатуры
Bus inputBus() {
    int num, rt;
    string drv;
    cout << "Enter bus number: ";
    cin >> num;
    cout << "Enter driver name: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, drv);
    cout << "Enter route number: ";
    cin >> rt;
    return Bus(num, drv, rt);
}

// Инициализация парка начальными автобусами
void initPark(SingleList<Bus>& park) {
    park.add(Bus(101, "Ivanov A.A.", 12));
    park.add(Bus(102, "Petrov B.B.", 15));
    park.add(Bus(103, "Sidorov C.C.", 12));
    park.add(Bus(104, "Kuznetsov D.D.", 18));
    park.add(Bus(105, "Smirnov E.E.", 15));
}

int main() {
    SingleList<Bus> park;   // автобусы в парке
    SingleList<Bus> route;  // автобусы на маршруте

    initPark(park);

    int choice;
    do {
        cout << "\n=== Bus Park Management ===\n";
        cout << "1. Show buses in park\n";
        cout << "2. Show buses on route\n";
        cout << "3. Departure (park -> route)\n";
        cout << "4. Arrival (route -> park)\n";
        cout << "5. Add new bus to park\n";
        cout << "0. Exit\n";
        cout << "Your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "\nBuses in park:\n";
                if (park.isEmpty())
                    cout << "(empty)\n";
                else
                    park.print();
                break;

            case 2:
                cout << "\nBuses on route:\n";
                if (route.isEmpty())
                    cout << "(empty)\n";
                else
                    route.print();
                break;

            case 3: {
                int num;
                cout << "Enter bus number to depart: ";
                cin >> num;
                Bus tmp(num, "", 0);
                Bus departing;
                if (park.removeAndGet(tmp, departing)) {
                    route.add(departing);
                    cout << "Bus " << departing.number << " departed to route.\n";
                } else {
                    cout << "Bus not found in park.\n";
                }
                break;
            }

            case 4: {
                int num;
                cout << "Enter bus number to arrive: ";
                cin >> num;
                Bus tmp(num, "", 0);
                Bus arriving;
                if (route.removeAndGet(tmp, arriving)) {
                    park.add(arriving);
                    cout << "Bus " << arriving.number << " arrived to park.\n";
                } else {
                    cout << "Bus not found on route.\n";
                }
                break;
            }

            case 5: {
                cout << "Enter new bus data:\n";
                Bus newBus = inputBus();
                // Проверка на уникальность номера (по желанию)
                if (park.find(newBus) || route.find(newBus)) {
                    cout << "Bus with this number already exists!\n";
                } else {
                    park.add(newBus);
                    cout << "Bus added to park.\n";
                }
                break;
            }

            case 0:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}