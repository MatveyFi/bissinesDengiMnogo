#include <iostream>
#include <string>
#include"blackjack.h"
#include <ctime>
using namespace std;

int main(){
	int choice = 1;
	while (choice == 1) {
		srand(time(NULL));
		playBlackjack();
		cout << "Хотите продолжить (1-да, 2 - нет)\n";
		cin >> choice;
	}
}