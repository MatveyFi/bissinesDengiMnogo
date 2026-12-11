#include <iostream>
#include <string>
#include"blackjack.h"
#include "drill.h"
#include <ctime>
#include <windows.h>
using namespace std;

int main(){
	SetConsoleOutputCP(1251);
	SetConsoleCP(1251);
	start:;
	cout << "     Выберите игру" << endl << "1.Black Jack" << endl << "2.Drill" << endl << "3.Выход" << endl;
	int ch = 0;
	while (ch != 1 and ch != 2 and ch != 3) {
		cin >> ch;
		if (ch != 1 and ch != 2 and ch != 3) {
			cout << "Некоректное число" << endl;
		}
	}
	if (ch == 1) {
		int choice = 1;
		while (choice == 1) {
			srand(time(NULL));
			playBlackjack();
			cout << "Хотите продолжить (1-да, 2 - нет)\n";
			cin >> choice;
		}
	}
	else if (ch == 2) {
		drill();
	}
	else if (ch == 3) {
		return 0;
	}
	goto start;
}