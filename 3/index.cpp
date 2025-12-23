#include <iostream>
#include <windows.h>
#include <cmath>

using namespace std;

int main1() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);

	double x;
	int n;
	cout << "Введите x: ";
	cin >> x;
	cout << "Введите n: ";
	cin >> n;

	double sum = 0.0;
	for (int i = 1; i <= n; i++) {
			sum += 2 * exp(i * sin(x)) + 3 * sqrt(abs(x));
	}

	cout << "y(x) = " << sum << endl;

	cin.get();
	cin.get();

	return 0;
}

int main() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);

	double a = 0.1;  
	double b = 1.0;   
	int k = 80;       

	double h = (b - a) / 10.0;

	cout << "x   y(x)   s(x)" << endl;

	for (double x = a; x <= b + 1e-12; x += h) {
		double y_val = sinh(x);

		double s_val = 0.0;
		for (int n = 0; n <= k; n++) {
				double term = pow(x, 2*n + 1) / tgamma(2*n + 1);
				s_val += term;
		}
		cout << x << "   " << y_val << "   " << s_val << endl;
	}

	cin.get();

	return 0;
}
