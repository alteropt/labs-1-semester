#include <iostream>
using namespace std;

int main() {
    int n, m;
    
    cout << "Введите количество строк n: ";
    cin >> n;
    
    cout << "Введите количество столбцов m: ";
    cin >> m;

    double **a = new double*[n];
    for (int i = 0; i < n; i++) a[i] = new double[m];

    cout << "Введите элементы матрицы построчно:" << endl;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> a[i][j];

    int count = 0;

    for (int j = 0; j < m; j++) {
        double sum = 0;

        for (int i = 0; i < n; i++) sum += a[i][j];

        for (int i = 0; i < n; i++)      
            if (a[i][j] > sum - a[i][j])
                count++;
    }

    cout << "Количество особых элементов: " << count << endl;

    for (int i = 0; i < n; i++) delete[] a[i];
    delete[] a;

    return 0;
}
