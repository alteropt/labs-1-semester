#include <iostream>
#include <windows.h>
using namespace std;

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    int count = 0;
    char c;
    bool inWord = false;

    while (cin.get(c) && c != '\n') {
        if (c == ' ') {
            if (inWord) {
                count++;
                inWord = false;
            }
        } else {
            inWord = true;
        }
    }

    if (inWord) count++;

    cout << "Количество слов: " << count << endl;
    cin.get();
    return 0;
}
