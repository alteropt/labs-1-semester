#include <iostream>
#include <windows.h>
#include <cmath>
using namespace std;

int main1() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);

	double x = 16.55e-3;
	double y = -2.75;
	double z = 0.15;

	double s = sqrt(10 * (cbrt(x) + pow(x, y + 2))) * (pow(asin(z), 2) - fabs(x - y));

	cout << "Результат: s = " << s << endl;
	cin.get();

	return 0;
}

int main() {
		SetConsoleCP(65001);
		SetConsoleOutputCP(65001);

    double leagues;
    cout << "Введите расстояние в морских лигах: ";
    cin >> leagues;

    double kilometers = leagues * 5.556; 
    cout << kilometers << " километров." << endl;

		cin.get();
		cin.get();

    return 0;
}
