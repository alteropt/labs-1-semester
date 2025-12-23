#include <iostream>
#include <windows.h>
using namespace std;

int main() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);

	int countWords = 0;
	bool inWord = false;
	char s;

	while(true) {
		while(cin.get(s) && s != '\n') {
			if(s == ' ' && inWord) {
				countWords++;
				inWord = false;
			} else if(s != ' ') inWord = true;
		}

		if(inWord) countWords++;

		if(countWords > 5) {
			break;
		} else {
			countWords = 0;
		}
	}

	cout << countWords;
	cin.get();
	return 0;
}

