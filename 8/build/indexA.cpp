#include <iostream>
#include <windows.h>
using namespace std;

struct Bus {
    int number;
    char departureTime[6];
    char destination[50];
    char arrivalTime[6];
};

bool isValidTime(const char time[6]) {
    if (time[2] != ':' || time[0] < '0' || time[0] > '2' || time[1] < '0' || time[1] > '9' || 
        time[3] < '0' || time[3] > '5' || time[4] < '0' || time[4] > '9' || time[5] != '\0') {
        return false;
    }
    int hours = (time[0] - '0') * 10 + (time[1] - '0');
    int minutes = (time[3] - '0') * 10 + (time[4] - '0');
    if (hours < 0 || hours > 23 || minutes < 0 || minutes > 59)
        return false;
    return true;
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    const int MAX_BUSES = 100;
    Bus buses[MAX_BUSES];
    int n;

    cout << "Введите количество рейсов: ";
    cin >> n;
    cin.ignore();

    for (int i = 0; i < n; ++i) {
        cout << "\n=== Ввод данных для рейса " << (i + 1) << " ===\n";
        cout << "Номер рейса: ";
        cin >> buses[i].number;
        cin.ignore();

        while (true) {
            cout << "Время отправления (HH:MM): ";
            cin.getline(buses[i].departureTime, 6);
            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Ошибка: введено некорректное значение. Попробуйте снова.\n";
                continue;
            }
            if (isValidTime(buses[i].departureTime)) break;
            cout << "Ошибка: время введено неверно. Попробуйте снова.\n";
        }

        cout << "Пункт назначения: ";
        cin.getline(buses[i].destination, 50);

        while (true) {
            cout << "Время прибытия (HH:MM): ";
            cin.getline(buses[i].arrivalTime, 6);
            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Ошибка: введено некорректное значение. Попробуйте снова.\n";
                continue;
            }
            if (isValidTime(buses[i].arrivalTime)) break;
            cout << "Ошибка: время введено неверно. Попробуйте снова.\n";
        }
    }

    cout << "\n=== Рейсы до Могилева ===\n";
    cout << "№ | Отправление | Пункт назначения | Прибытие\n";
    cout << "-----------------------------------------------\n";

    for (int i = 0; i < n; ++i) {
        bool isMogilev = true;
        char target[] = "Могилев";
        for (int j = 0; target[j] != '\0'; ++j) {
            if (buses[i].destination[j] != target[j]) {
                isMogilev = false;
                break;
            }
        }
        if (isMogilev) {
            cout << buses[i].number << " | "
                 << buses[i].departureTime << "     | "
                 << buses[i].destination << "           | "
                 << buses[i].arrivalTime << "\n";
        }
    }

    cin.get();
    cin.get();

    return 0;
}
