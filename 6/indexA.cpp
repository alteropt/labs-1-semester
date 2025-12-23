#include <iostream>
#include <cmath>
using namespace std;

double computeY(double x, int n) {
    double y = 0;
    for (int i = 1; i <= n; ++i) y += sin(i*i) - 3*exp(i*x);
    return y;
}

int main() {
    double a = 0.36, b = 0.9;
    int n = 6;
    double h = (b - a)/10;

    cout << "x\ty(x, n)\n------------------------" << endl;
    for (double x = a; x <= b + 1e-9; x += h)
        cout << x << "\t" << computeY(x,n) << endl;

    return 0;
}

