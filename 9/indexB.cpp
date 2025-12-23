#include <iostream>
#include <fstream>
#include <windows.h>
using namespace std;

struct Bus {
    int number;
    char departureTime[6];
    char destination[50];
    char arrivalTime[6];
};

bool isValidTime(const char time[6]) {
    if (time[2] != ':' || time[0] < '0' || time[0] > '2' ||
        time[1] < '0' || time[1] > '9' ||
        time[3] < '0' || time[3] > '5' ||
        time[4] < '0' || time[4] > '9')
        return false;

    int h = (time[0] - '0') * 10 + (time[1] - '0');
    int m = (time[3] - '0') * 10 + (time[4] - '0');
    return h <= 23 && m <= 59;
}

int timeToMinutes(const char time[6]) {
    return (time[0] - '0') * 600 + (time[1] - '0') * 60 +
           (time[3] - '0') * 10 + (time[4] - '0');
}

bool isDestination(const Bus& bus, const char target[50]) {
    for (int i = 0; target[i] != '\0'; i++)
        if (bus.destination[i] != target[i]) return false;
    return true;
}

void writeBinaryFile() {
    Bus buses[200], bus;
    int nOld = 0, nNew;

    ifstream fin("buses.bin", ios::binary);
    if (fin) {
        fin.read((char*)&nOld, sizeof(nOld));
        for (int i = 0; i < nOld; i++)
            fin.read((char*)&buses[i], sizeof(Bus));
        fin.close();
    }

    cout << "Введите количество добавляемых рейсов: ";
    cin >> nNew;
    cin.ignore();

    for (int i = 0; i < nNew; i++) {
        cout << "\nРейс " << nOld + i + 1 << endl;

        cout << "Номер рейса: ";
        cin >> bus.number;
        cin.ignore();

        do {
            cout << "Время отправления (HH:MM): ";
            cin.getline(bus.departureTime, 6);
        } while (!isValidTime(bus.departureTime));

        cout << "Пункт назначения: ";
        cin.getline(bus.destination, 50);

        do {
            cout << "Время прибытия (HH:MM): ";
            cin.getline(bus.arrivalTime, 6);
        } while (!isValidTime(bus.arrivalTime));

        buses[nOld + i] = bus;
    }

    int total = nOld + nNew;

    for (int i = 0; i < total - 1; i++)
        for (int j = 0; j < total - i - 1; j++)
            if (timeToMinutes(buses[j].departureTime) >
                timeToMinutes(buses[j + 1].departureTime))
                swap(buses[j], buses[j + 1]);

    ofstream fout("buses.bin", ios::binary | ios::trunc);
    fout.write((char*)&total, sizeof(total));
    for (int i = 0; i < total; i++)
        fout.write((char*)&buses[i], sizeof(Bus));
    fout.close();
}

int readBinaryFile(Bus buses[]) {
    ifstream fin("buses.bin", ios::binary);
    int n = 0;

    if (!fin) return 0;

    fin.read((char*)&n, sizeof(n));
    for (int i = 0; i < n; i++)
        fin.read((char*)&buses[i], sizeof(Bus));

    fin.close();
    return n;
}

int filterAndSort(Bus buses[], int n, Bus result[]) {
    int count = 0;

    for (int i = 0; i < n; i++)
        if (isDestination(buses[i], "Гродно"))
            result[count++] = buses[i];

    for (int i = 0; i < count - 1; i++)
        for (int j = 0; j < count - i - 1; j++)
            if (timeToMinutes(result[j].departureTime) >
                timeToMinutes(result[j + 1].departureTime))
                swap(result[j], result[j + 1]);

    return count;
}

void printToScreen(Bus buses[], int count) {
    cout << "\nРейсы до Гродно:\n";
    cout << "№ | Отправление | Пункт | Прибытие\n";
    for (int i = 0; i < count; i++)
        cout << buses[i].number << " | "
             << buses[i].departureTime << " | "
             << buses[i].destination << " | "
             << buses[i].arrivalTime << endl;
}

void printToTextFile(Bus buses[], int count) {
    ofstream fout("resultB.txt", ios::trunc);
    for (int i = 0; i < count; i++)
        fout << buses[i].number << " "
             << buses[i].departureTime << " "
             << buses[i].destination << " "
             << buses[i].arrivalTime << endl;
    fout.close();
}

void clearBinaryFile() {
    ofstream fout("buses.bin", ios::binary | ios::trunc);
    int n = 0;
    fout.write((char*)&n, sizeof(n));
    fout.close();
}

void menu() {
    Bus buses[100], result[100];
    int n = 0, count = 0, choice;

    do {
        cout << "\n1. Добавить рейсы (с сортировкой)";
        cout << "\n2. Прочитать данные из файла";
        cout << "\n3. Вывести результат на экран";
        cout << "\n4. Вывести результат в текстовый файл";
        cout << "\n5. Очистить бинарный файл";
        cout << "\n0. Выход\n";
        cout << "Выбор: ";
        cin >> choice;

        switch (choice) {
            case 1:
                writeBinaryFile();
                break;
            case 2:
                n = readBinaryFile(buses);
                count = filterAndSort(buses, n, result);
                break;
            case 3:
                printToScreen(result, count);
                break;
            case 4:
                printToTextFile(result, count);
                break;
            case 5:
                clearBinaryFile();
                n = 0;
                count = 0;
                break;
        }
    } while (choice != 0);
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    menu();
    return 0;
}
