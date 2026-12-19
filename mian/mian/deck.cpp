#include "deck.h"
#include <iostream>
#include <string>

using namespace std;

void createDeck(Card deck[]) {
  string mast[] = { "Черви", "Бубны", "Крести", "Пики" };
  string ranks[] = { "2", "3", "4", "5", "6", "7", "8", "9", "10", "Валет", "Дама", "Король", "Туз" };
  int values[] =    { 2,   3,   4,   5,   6,   7,   8,   9,   10,    10,      10,     10,      11 };

  int index = 0;

  for (int s = 0; s < 4; s++) {
    for (int r = 0; r < 13; r++) {
      deck[index].mast = mast[s];
      deck[index].rank = ranks[r];
      deck[index].value = values[r];
      index++;
    }
  }

  for (int i = 0; i < 52; i++) {
    int randomIndex = rand() % 52;
    Card temp = deck[i];           
    deck[i] = deck[randomIndex];   
    deck[randomIndex] = temp;   
  }
}

int calculateScore(Card hand[], int CardCount) {
  int score = 0;
  int aces = 0;

  for (int i = 0; i < CardCount; i++) {
    score += hand[i].value;
    if (hand[i].rank == "Туз")
      aces++;
  }

  while (score > 21 && aces > 0) {
    score -= 10;
    aces--;
  }
  
  return score;
}

Card drawCard(Card deck[], int& deckIndex) {
  Card c = deck[deckIndex]; 
  deckIndex++;              
  return c;      
}


void printHand(string owner, Card hand[], int cardCount, bool hideFirst) {
  cout << owner << ": ";

  for (int i = 0; i < cardCount; i++) {
    if (i == 0 && hideFirst) {
      cout << "[Скрытая карта] ";
    }
    else {
      cout << "[" << hand[i].rank << " " << hand[i].mast << "] ";
    }
  }

  if (!hideFirst) {
    cout << "(Очки: " << calculateScore(hand, cardCount) << ")";
  }
  cout << endl;
}
