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

int timeToMinutes(const char time[6]) {
    int hours = (time[0] - '0') * 10 + (time[1] - '0');
    int minutes = (time[3] - '0') * 10 + (time[4] - '0');
    return hours * 60 + minutes;
}

bool isDestination(const Bus &bus, const char target[50]) {
    for (int i = 0; target[i] != '\0'; ++i) {
        if (bus.destination[i] != target[i]) return false;
    }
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

    Bus grodnoBuses[MAX_BUSES];
    int countGrodno = 0;
    for (int i = 0; i < n; ++i) {
        if (isDestination(buses[i], "Гродно")) {
            grodnoBuses[countGrodno++] = buses[i];
        }
    }

    for (int i = 0; i < countGrodno - 1; ++i) {
        for (int j = 0; j < countGrodno - i - 1; ++j) {
            if (timeToMinutes(grodnoBuses[j].departureTime) > timeToMinutes(grodnoBuses[j + 1].departureTime)) {
                Bus temp = grodnoBuses[j];
                grodnoBuses[j] = grodnoBuses[j + 1];
                grodnoBuses[j + 1] = temp;
            }
        }
    }

    cout << "\n=== Рейсы до Гродно по возрастанию времени отправления ===\n";
    cout << "№ | Отправление | Пункт назначения | Прибытие\n";
    cout << "-----------------------------------------------\n";
    for (int i = 0; i < countGrodno; ++i) {
        cout << grodnoBuses[i].number << " | "
             << grodnoBuses[i].departureTime << "     | "
             << grodnoBuses[i].destination << "           | "
             << grodnoBuses[i].arrivalTime << "\n";
    }

    cin.get();
    cin.get();

    return 0;
}
