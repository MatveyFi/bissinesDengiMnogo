#include <iostream>
#include <stdlib.h>
#include <conio.h>
#include "game.h"
using namespace std;

void coutMenu(const string menu, int consoleWidth = 120) {  //Îòñòóïû
	int padding = (consoleWidth - menu.length()) / 2;
	if (padding > 0) {
		cout << string(padding, ' ');
	}
	cout << menu << endl;
}

void russianRoulette() {
	double balance = 125, multiplier, basemultiplier = 1.3;
	int roundNumber = 1, osechka = 0, rengen = 0;
	bool ActiveGame = false, helmet = false;
	srand(time(NULL));
	while (true) {
		system("cls");
		if (!ActiveGame) {                 //Ìåíþ
			coutMenu("=== ÄÎÁÐÎ ÏÎÆÀËÎÂÀÒÜ Â ÐÓÑÑÊÓÞ ÐÓËÅÒÊÓ ===");
			cout << string(3, '\n');
			coutMenu("×ÒÎÁÛ ÈÑÏÛÒÀÒÜ ÓÄÀ×Ó ÍÀÆÌÈÒÅ ENTER");
			cout << string(3, '\n');
			coutMenu("ÏÐÀÂÈËÀ ÈÃÐÛ (R)");
			cout << string(3, '\n');
			coutMenu("ÂÛÕÎÄ (Esc)");
			cout << string(15, '\n');
			coutMenu("Èãðà ðàáîàòåò òîëüêî íà àíãëèéñêîé ðàñêëàäêå EN");
		}
		else {                      //Ìåíþ âî âðåìÿ èãðû
			cout << "Áàëàíñ: " << balance << " | " << "Ìíîæèòåëü: " << multiplier << "x" << endl;
			coutMenu("=== ÏÐÎÄÎËÆÈÒÜ ÈÃÐÓ ===");
			cout << string(3, '\n');
			coutMenu("ØÓËÅÐÑÊÈÉ ÌÀÃÀÇÈÍ (S)");
		}
		int key = _getch();
		if (!ActiveGame) {   //Ñòàðò èãðû
			if (key == 13) {
				balance = 125, multiplier = 1.3, basemultiplier = 1.3;
				roundNumber = 1;
				ActiveGame = true;
				startGame(balance, multiplier, roundNumber, ActiveGame, osechka, basemultiplier, rengen, helmet);
			}
			else if (key == 'R' || key == 'r' || key == 'Ê' || key == 'ê') {  //Ïðàâèëà
				ruleGame();
			}
			else if (key == 27) {   //Âûõîä
				break;
			}
		}
		else {
			if (key == 13) {   //Ïðîäîëæèòü èãðó
				startGame(balance, multiplier, roundNumber, ActiveGame, osechka, basemultiplier, rengen, helmet);
			}
			else if (key == 'S' || key == 's' || key == 'Û' || key == 'û') {  //Øóëåðñêèé ìàãàçèí
				shopGame(balance, multiplier, roundNumber ,osechka, basemultiplier, rengen, helmet);
			}
			else if (key == 27) {   //Âûõîä
				break;
			}
		}
	}
	return;
}