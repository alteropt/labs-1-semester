#include <iostream>
#include <windows.h>
using namespace std;

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    char currentChar;
    char currentWord[100];
    int currentWordLength = 0;
    bool isFirstWord = true;

    while (cin.get(currentChar) && currentChar != '\n') {
        if (currentChar != ' ') {
            currentWord[currentWordLength++] = currentChar;
        } else if (currentWordLength > 0) {
            bool containsR = false;
            for (int i = 0; i < currentWordLength; i++) {
                if (currentWord[i] == 'r') containsR = true;
            }
            if (!containsR) {
                if (!isFirstWord) cout << ' ';
                for (int i = 0; i < currentWordLength; i++) cout << currentWord[i];
                isFirstWord = false;
            }
            currentWordLength = 0;
        }
    }

    if (currentWordLength > 0) {
        bool containsR = false;
        for (int i = 0; i < currentWordLength; i++) {
            if (currentWord[i] == 'r') containsR = true;
        }
        if (!containsR) {
            if (!isFirstWord) cout << ' ';
            for (int i = 0; i < currentWordLength; i++) cout << currentWord[i];
        }
    }

    cout << endl;
    cin.get();

    return 0;
}
