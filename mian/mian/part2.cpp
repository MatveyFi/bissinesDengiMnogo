#include "blackjack.h"
#include "deck.h"
#include <iostream>
using namespace std;

void playBlackjack(double& balance) {
	double bet = 0;
	cout << "\n================ БЛЭКДЖЕК ================\n" << endl;
	cout << "Ваш баланс: " << balance << "\nВведите ставку: ";
	while (true) {
		cin >> bet;
		if (bet > 0 && bet <= balance) {
			break;
		}
		cout << "Неверная ставка! Введите сумму от 1 до " << balance << ": ";
	}
	balance -= bet;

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

	while (true) {
		printHand("Игрок", playerHand, playercout, false);
		printHand("Дилер", dealerHand, dealerCout, true);

		int score = calculateScore(playerHand, playercout);
		if (score >= 21) {
			break;
		}

		cout << "1 - Взять карту, 2 - Хватит." << endl;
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
		cout << "Перебор! Вы проиграли " << bet << " монет." << endl;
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
		double win = bet * 2;
		balance += win;
		cout << "У дилера перебор! Вы победили! Выигрыш: +" << win << " монет." << endl;
	}
	else if (playerScore > dealerScore) {
		double win = bet * 2;
		balance += win;
		cout << "Вы победили! Выигрыш: +" << win << " монет." << endl;
	}
	else if (dealerScore > playerScore) {
		cout << "Победа дилера! Вы потеряли ставку." << endl;
	}
	else {
		balance += bet;
		cout << "Ничья! Ставка возвращена." << endl;
	}

	cout << "==========================================\n" << endl;
}
