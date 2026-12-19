#include <iostream>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include "game.h"
using namespace std;

void coutMenu(const string menu, int consoleWidth = 120) {
	int padding = (consoleWidth - menu.length()) / 2;
	if (padding > 0) {
		cout << string(padding, ' ');
	}
	cout << menu << endl;
}

void russianRoulette(double& balance) {
	double multiplier = 1.3, basemultiplier = 1.3;
	int roundNumber = 1, osechka = 0, rengen = 0;
	bool ActiveGame = false, helmet = false;
	while (true) {
		system("cls");
		cout << "Общий баланс: " << balance << endl;
		if (!ActiveGame) {
			coutMenu("=== ДОБРО ПОЖАЛОВАТЬ В РУССКУЮ РУЛЕТКУ ===");
			cout << string(3, '\n');
			coutMenu("ЧТОБЫ ИСПЫТАТЬ УДАЧУ НАЖМИТЕ ENTER");
			cout << string(3, '\n');
			coutMenu("ПРАВИЛА ИГРЫ (R)");
			cout << string(3, '\n');
			coutMenu("ВЫХОД (Esc)");
			cout << string(15, '\n');
			coutMenu("Игра работает только на английской раскладке EN");
		}
		else {
			cout << "Баланс: " << balance << " | " << "Множитель: " << multiplier << "x" << endl;
			coutMenu("=== ПРОДОЛЖИТЬ ИГРУ (Enter) ===");
			cout << string(3, '\n');
			coutMenu("ШУЛЕРСКИЙ МАГАЗИН (S)");
			cout << string(3, '\n');
			coutMenu("ВЫХОД В ГЛАВНОЕ МЕНЮ (Esc)");
		}
		int key = _getch();
		if (!ActiveGame) {
			if (key == 13) {
				if (balance <= 0) {
					system("cls");
					coutMenu("=== НА СЧЕТУ 0 МОНЕТ ===");
					Sleep(1500);
					continue;
				}
				multiplier = 1.3, basemultiplier = 1.3;
				roundNumber = 1;
				ActiveGame = true;
				startGame(balance, multiplier, roundNumber, ActiveGame, osechka, basemultiplier, rengen, helmet);
			}
			else if (key == 'R' || key == 'r' || key == 'К' || key == 'к') {
				ruleGame();
			}
			else if (key == 27) {
				break;
			}
		}
		else {
			if (key == 13) {
				startGame(balance, multiplier, roundNumber, ActiveGame, osechka, basemultiplier, rengen, helmet);
			}
			else if (key == 'S' || key == 's' || key == 'Ы' || key == 'ы') {
				shopGame(balance, multiplier, roundNumber ,osechka, basemultiplier, rengen, helmet);
			}
			else if (key == 27) {
				break;
			}
		}
	}
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);
	return;
}
