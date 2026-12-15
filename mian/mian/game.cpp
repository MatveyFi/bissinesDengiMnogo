#include "game.h"
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <windows.h>
#include <conio.h>
using namespace std;

void loadDrum(int ruletka[6]) {   //Заполнение барабана 
	for (int i = 0; i < 6; i++) {
		ruletka[i] = 0;
	}
	ruletka[rand() % 6] = 1;
}

void coutGame(const string game, int consoleWidth = 120) {  //Отступы
	int padding = (consoleWidth - game.length()) / 2;
	if (padding > 0) {
		cout << string(padding, ' ');
	}
	cout << game << endl;
}

void startGame(double& balance, double& multiplier, int& roundNumber, bool& ActiveGame, int& osechka, double& basemultiplier, int& rengen, bool& helmet) {    //Набор переменных
	SetConsoleOutputCP(1251);
	SetConsoleCP(1251);
	system("cls");
	double bet = 0, percent = 83.33;
	int drum[6];
	int key;
	bool live = true;
	bool percentos = true;
	
	if (balance <= 0) {                                         //Проигрыш, если к концу раунда осталось 0 монет
		system("cls");
		coutGame("=== ВЫ ОБАНКРОТИЛИСЬ! НА СЧЕТУ 0 МОНЕТ ===");
		Sleep(2000);
		ActiveGame = false;
		return;
	}

	balance *= 0.8; //Комиссия 20%

	cout << "Баланс: " << balance << " | " << "Множитель: " << multiplier << "x\n\n";
	cout << "Введите ставку: ";
	do {
		cin >> bet;
	} while (bet <= 0 || bet > balance);
	cout << "\n";
	balance = balance - bet;
	cout << "Баланс: " << balance << " | " << "Множитель: " << multiplier << "x\n\n";
	loadDrum(drum);
	for (int currentSlot = 0; currentSlot < 6 && live; currentSlot++) { //Начало раунда
		if (rengen > 0) {                                               //Рентген
			cout << "Использовать рентген: " << rengen << endl;
			do {
				key = _getch();
			} while ((rengen <= 0 || key != 50) && key != 13);
			if (key == 27) {
				break;
			}
			if (key == 50) {
				rengen--;
				cout << "Рентген использован\n";
				Sleep(500);
				if (drum[currentSlot] == 0) {
					cout << "Холостой патрон\n";
					coutGame("=== Рискнете дальше ===?\n");
					key = _getch();
					if (key == 27) {
						break;
					}
				}
				else {
					cout << "Боевой патрон";
					coutGame("=== Рискнете дальше? ===\n");
					key = _getch();
					if (key == 27) {
						break;
					}
				}
			}
		}
		coutGame("=== БАРАБАН ГОТОВ ===");
		cout << endl << "Шанс выжить: " << percent << "%\n";
		if (osechka > 0) {                                              //Осечка (только с магазином)
			cout << "Использовать осечку: " << osechka << endl;
		}
			do {
				key = _getch();
			} while ((osechka <= 0 || key != 49) && key != 13);
			if (key == 27) {
				break;
			}
			if (key == 49) {
				osechka--;
				cout << "Осечка использована\n";
				Sleep(1000);
				if (drum[currentSlot] == 1) {
					cout << "Выброшен боевой патрон!\n";
					percent = 100;
					if (percent == 100) {
						percentos = false;
					}
				}
				else {
					cout << "Выброшен холостой патрон!\n";
					percent -= 16.67;
				}
				Sleep(1000);
				continue;
			}
			if (percentos == true) {
				percent -= 16.67;
			}
		coutGame("=== Прокрутка ===");
		Sleep(3000);
		coutGame("=== Выстрел ===");
		Sleep(500);
			if (drum[currentSlot] == 0) {      //Результат выстрела
				coutGame("=== УДАЧА НА ВАШЕЙ СТОРОНЕ ===");              //Холостой патрое
				bet *= multiplier;
				multiplier += 0.1;
				cout << "Баланс: " << balance << " | " << "Множитель: " << multiplier << "x\n\n";
				cout << "Текущий выигрыш: " << bet << endl;
				coutGame("=== Рискнете или закончите раунд? ===");  
				do {
					key = _getch();
				} while (key != 13 && key != 27); 

				if (key == 27) {
					balance += bet;
					roundNumber++;
					multiplier = basemultiplier;
					return;
				}
			}
			if (drum[currentSlot] == 1) {                  //Боевой патрон
				if (helmet == true) {
					helmet = false;
					coutGame("=== ПУЛЯ ЗАСТРЯЛА В ШЛЕМЕ ===");
					Sleep(500);
					coutGame("=== Вы потеряли 50% баланса и весь куш ===");
					balance *= 0.5;
					roundNumber++;
					multiplier = basemultiplier;
					_getch();
					return;
				}
				else {
					coutGame("=== ВЫ БЫЛИ УБИТЫ ===");
					live = false;
			}
			}
		}
	if (live) {            //Если пережить все 6 выстрелов(только с магазином)
		balance += bet;
		multiplier = basemultiplier;
		roundNumber++;
		return;
	}
	ActiveGame = false;
	cout << string(2, '\n');                   //Статистика
	cout << "Статистика:\n";
	cout << "Количество прожитых раундов: ";
	cout << roundNumber - 1 << endl;
	cout << "Количество денег: ";
	cout << balance << endl;
	cout << "Нажмите любую клавишу для выхода в меню...";
	_getch();
}