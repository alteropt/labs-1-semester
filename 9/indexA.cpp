#include <iostream>
#include <fstream>
using namespace std;

int main() {
    ofstream binOut("numbers.bin", ios::binary);
    double x;

    cout << "Введите 10 действительных чисел:\n";
    for (int i = 0; i < 10; i++) {
        cin >> x;
        binOut.write((char*)&x, sizeof(x));
    }

    binOut.close();

    ifstream binIn("numbers.bin", ios::binary);

    int positive = 0, negative = 0;

    for (int i = 0; i < 10; i++) {
        binIn.read((char*)&x, sizeof(x));
        if (x > 0) positive++;
        else if (x < 0) negative++;
    }

    binIn.close();

    ofstream textOut("result.txt");

    cout << "Положительных: " << positive << endl;
    cout << "Отрицательных: " << negative << endl;

    textOut << "Положительных: " << positive << endl;
    textOut << "Отрицательных: " << negative << endl;

    if (positive > negative) {
        cout << "Больше положительных чисел\n";
        textOut << "Больше положительных чисел\n";
    } else if (negative > positive) {
        cout << "Больше отрицательных чисел\n";
        textOut << "Больше отрицательных чисел\n";
    } else {
        cout << "Количество положительных и отрицательных одинаково\n";
        textOut << "Количество положительных и отрицательных одинаково\n";
    }

    textOut.close();

    return 0;
}
