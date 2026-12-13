#include"blackjack.h"
#include"deck.h"
#include<iostream>
using namespace std;

void playBlackjack() {
	Card deck[52];
	int deckIndex = 0;
	Card playerHand[12];
	int playercout = 0;
	Card dealerHand[12];
	int dealerCout = 0;
	createDeck(deck);
	playerHand[playercout++] = drawCard(deck, deckIndex);
	dealerHand[dealerCout++] = drawCard(deck, deckIndex);
	playerHand[playercout++] = drawCard(deck, deckIndex);
	dealerHand[dealerCout++] = drawCard(deck, deckIndex);

	cout << "\n================ БЛЭКДЖЕК ================\n" << endl;

	while (true) {
		printHand("Игрок", playerHand, playercout, false);
		printHand("Дилер", dealerHand, dealerCout, true);

		int score = calculateScore(playerHand, playercout);
		if (score >= 21) {
			break;
		}

		cout << "1 - Взять кврту, 2 - Хватит." << endl;
		cout << "Ваше действие = ";
		string choise;
		cin >> choise;
		cout << "\n------------------------------------------\n" << endl;
		if (choise == "1") {
			playerHand[playercout++] = drawCard(deck, deckIndex);
		}
		else if (choise == "2") {
			break;
		}
		else {
			cout << "ну не ну ты чёто не то\n\n\n";
		}
	}
int playerScore = calculateScore(playerHand, playercout);
if (playerScore > 21) {
	cout << "Перебор! Вы проиграли." << endl ;
	cout << "==========================================\n" << endl;
	return;
}

cout << "Ход дилера...\n" << endl;
while (calculateScore(dealerHand, dealerCout) < 17) {
	dealerHand[dealerCout++] = drawCard(deck, deckIndex);
}

int dealerScore = calculateScore(dealerHand, dealerCout);
cout << "\n------------------------------------------" << endl;

printHand("Дилер", dealerHand, dealerCout, false);
printHand("Игрок", playerHand, playercout, false);

if (dealerScore > 21) {
	cout << "У диллера перебор! вы победили!" << endl;
}
else if (playerScore > dealerScore) {
	cout << "Вы победили!" << endl;
}
else if (dealerScore > playerScore) {
	cout << "Победа диллера!" << endl;
}
else
{
	cout << "Ничья!";
	
}

cout << "==========================================\n" << endl;
}
