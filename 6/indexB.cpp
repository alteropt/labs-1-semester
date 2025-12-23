#include <iostream>
#include <cmath>
using namespace std;

double y_func(double x);
double s_series(double x, double *eps_ptr);

int main() {
    double a = -9.0;
    double b = 9.0;
    double eps = 1e-3;
    double *eps_ptr = &eps;

    const int steps = 10;
    double step = (a - b) / steps;

    cout << "x y s" << endl;
    for (int i = 0; i <= steps; ++i) {
        double x = a + i * step;
        double y = y_func(x);
        double s = s_series(x, eps_ptr);
        cout << x << " " << y << " " << s << endl;
    }
    return 0;
}

double y_func(double x) {
    return cos(x - 4.0);
}

double s_series(double x, double *eps_ptr) {
    double eps = *eps_ptr;
    double diff = 4.0 - x;
    double diff2 = diff * diff;
    double sum = 1.0;
    double term = 1.0;
    int n = 1;
    while (true) {
        double denom = (2.0 * n - 1.0) * (2.0 * n);
        term = term * ( - diff2 ) / denom;
        if (fabs(term) < eps) break;
        sum += term;
        ++n;
        if (n > 1000) break;
    }
    return sum;
}
