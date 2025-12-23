#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Введите количество элементов массива: ";
    cin >> n;

    int* arr = new int[n];

    cout << "Введите элементы массива: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    int minIndex = 0;
    int maxIndex = 0;

    for (int i = 1; i < n; i++) {
        if (arr[i] < arr[minIndex]) {
            minIndex = i;
        }
        if (arr[i] > arr[maxIndex]) {
            maxIndex = i;
        }
    }

    cout << "Минимальный элемент: " << arr[minIndex] << endl;
    cout << "Максимальный элемент: " << arr[maxIndex] << endl;


    return 0;
}