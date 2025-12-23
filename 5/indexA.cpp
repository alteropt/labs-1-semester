#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Введите количество элементов: ";
    cin >> n;

    double *arr = new double[n];

    cout << "Введите элементы массива:\n";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    double minVal = arr[0];
    double maxVal = arr[0];
    double sum = 0;

    for (int i = 0; i < n; i++) {
        if (arr[i] < minVal) minVal = arr[i];
        if (arr[i] > maxVal) maxVal = arr[i];
        sum += arr[i];
    }

    double avg = sum / n;

    cout << "Минимум: " << minVal << endl;
    cout << "Максимум: " << maxVal << endl;
    cout << "Среднее: " << avg << endl;

    delete[] arr; 

    return 0;
}
