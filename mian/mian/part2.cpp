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
	initAndShuffleDeck(deck);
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

		cout << "1 - Взять кврту, 2 - Хватит.";
		int choise;
		cin >> choise;
		if (choise == 1) {
			playerHand[playercout++] = drawCard(deck, deckIndex);
		}
		else if (choise == 2) 
			break;
		}


	}


}
