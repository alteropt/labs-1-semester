#include <windows.h>
#include <iostream>
#include <cmath>
#include <string>
using namespace std;

int main() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);
	double x, y, g;
	int choice;

	cout << "Введите x и y: ";
	cin >> x >> y;

	if (y == 0) {
			cout << "Нельзя делить на ноль!" << endl;
			cin.get();
			cin.get();
			return 0;
	}

	cout << "Выберите функцию f(x):" << endl;
	cout << "1. sinh(x)" << endl;
	cout << "2. x^2" << endl;
	cout << "3. e^x" << endl;
	cout << "Ваш выбор: " << endl;
	cin >> choice;

	double f;
	string f_string;

	switch (choice) {
			case 1:
					f = sinh(x);
					f_string = "sinh(" + to_string(x) + ")";
					break;
			case 2:
					f = x * x;
					f_string = to_string(x) + " * " + to_string(x);
					break;
			case 3:
					f = exp(x);
					f_string = "exp(" + to_string(x) + ")";
					break;
			default:
					cout << "Неверный выбор. Используется f(x) = sin(x)." << endl;
					f = sin(x);
	}

	double ratio = x / y;

	if (ratio == 0) {
			g = exp(f - y) + cbrt(x);
			cout << "Формула подсчета: exp(" << f_string << " - " << y << ") + cbrt(" << x << ")" << endl;
	}
	else if (ratio > -5 && ratio < 0) {
			g = x * x - log(y * y + x);
			cout << "Формула подсчета: " << x << " * " << x << " - log(" << y << " * " << y << " + " << x << ")" << endl;
	}
	else {
			g = 2 * pow(f, 2) - pow(y, 3);
			cout << "Формула подсчета: 2 * pow(" << f_string << ", 2) - pow(" << y << ", 3)" << endl;
	}

	cout << "g = " << g << endl;

	cin.get();
	cin.get();

	return 0;
}

int main1() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);

	double a, b, c;
	cout << "Введите три действительных числа: ";
	cin >> a >> b >> c;

	double sum = 0;

	if (a > 0) sum += a;
	if (b > 0) sum += b;
	if (c > 0) sum += c;

	cout << "Сумма положительных чисел = " << sum << endl;

	cin.get();
	cin.get();

	return 0;
}
