#include "game.h"
#include <iostream>
#include <conio.h> 
#include <string>
using namespace std;

void coutShop(const string menu, int consoleWidth = 120) {  //Отступы
	int padding = (consoleWidth - menu.length()) / 2;
	if (padding > 0) {
		cout << string(padding, ' ');
	}
	cout << menu << endl;
}

void shopGame(double& balance, double& multiplier, int& roundNumber,int& osechka, double& basemultiplier, int& rengen, bool& helmet) {
	int priceOsechka = 150;
	int priceRengen = 350;
	int priceHelmet = 2000;

	if (roundNumber > 4) {                           // Цены растут c 5 раунда
		priceOsechka += (roundNumber - 4) * 100;
		priceRengen += (roundNumber - 4) * 150;
		priceHelmet += (roundNumber - 4) * 1000;
	}
	int key;
	while (true) {
		system("cls");
		cout << "Баланс: " << balance << " | " << "Множитель: " << multiplier << "x\n";
		coutShop("=== ШУЛЕРСКИЙ МАГАЗИН ===");
		cout << string(2, '\n');
		coutShop("Осечка (1) - " + to_string(priceOsechka) + " монет");
		cout << string(2, '\n');
		coutShop("Рентген (2) - " + to_string(priceRengen) + " монет");
		cout << string(2, '\n');
		if (helmet == false) {
			coutShop("Защитный шлем (3) - " + to_string(priceHelmet) + " монет");
		}
		else {
			coutShop(" Защитный шлем (3) - КУПЛЕНО");
		}
		cout << string(2, '\n');
		if (basemultiplier == 1.3) {                              //Прокачка множителя
			coutShop("Множитель 1.5x (4) - 400 монет");
		}
		else if (basemultiplier == 1.5) {
			coutShop("Множитель 1.7x (4) - 1500 монет");
		}
		else {
			coutShop("Множитель (4) - КУПЛЕНО");
		}
		key = _getch();
		if (key == 49) {                  //Осечка
			if (balance >= priceOsechka) {
				balance -= priceOsechka;
				osechka++;
				cout << "Вы купили Осечку! В инвентаре: " << osechka;
			}
			else {
				cout << "Недостаточно средств";
			}
			_getch();
		}

		if (key == 50) {                  //Рентген
				if (balance >= priceRengen) {
					balance -= priceRengen;
					rengen++;
					cout << "Вы купили Рентген! В инвентаре: " << rengen;
				}
				else {
					cout << "Недостаточно средств";
				}
				_getch();
		}
		if (key == 51) {                          // Защитный шлем
			if (helmet == false) {
				if (balance >= priceHelmet) {
					balance -= priceHelmet;
					helmet = true;
					cout << "Вы купили Защитный шлем!";
				}
				else {
					cout << "Недостаточно средств";
				}
			}
			else {
				cout << "Шлем уже куплен!";
			}
			_getch();
		}


		if (key == 52) {                   // Множитель
			if (basemultiplier == 1.3) {
				if (balance >= 400) {
					balance -= 400;
					basemultiplier = 1.5;
					multiplier = basemultiplier;
					cout << "Вы купили множитель 1.5x!\n";
				}
				else {
					cout << "Недостаточно средств";
				}
				_getch();
			}
			else if (basemultiplier == 1.5) {
				if (balance >= 1500) {
					balance -= 1500;
					basemultiplier = 1.7;
					multiplier = basemultiplier;
					cout << "Вы купили множитель 1.7x!\n";
				}
				else {
					cout << "Недостаточно средств";
				}
				_getch();
			}
			else { 
				cout << "Максимальный множитель уже куплен!";
				_getch();
			}
		}
		
		if (key == 27) { 
			break;
		}
	} 
} 
