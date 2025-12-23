#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Введите количество элементов: ";
    cin >> n;

    int* arr = new int[n];
    cout << "Введите элементы: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    int* result = new int[n];
    int resSize = 0;

    for (int i = 0; i < n; i++) {
        int count = 0;
        for (int j = 0; j < n; j++) {
            if (arr[i] == arr[j]) count++;
        }
        if (count == 1) {
            result[resSize] = arr[i];
            resSize++;
        }
    }

    cout << "Результат: ";
    for (int i = 0; i < resSize; i++) {
        cout << result[i] << " ";
    }
    cout << endl;

    delete[] arr;
    delete[] result;

    return 0;
}
