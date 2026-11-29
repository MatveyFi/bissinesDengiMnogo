#pragma once
#include <string>

using namespace std;

struct Card {
  string mast;
  string rank;
  int value;
};

void createDeck(Card deck[]);
Card drawCard(Card deck[], int& deckIndex);
int calculateScore(Card hand[], int cardCount);
void printHand(string owner, Card hand[], int cardCount, bool hideFirst);
