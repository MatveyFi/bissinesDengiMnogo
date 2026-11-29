#include "deck.h"
#include <iostream>
#include <string>

using namespace std;

void createDeck(Card deck[]) {
  string mast[] = { "Черви", "Бубны", "Крести", "Пики" };
  string ranks[] = { "2", "3", "4", "5", "6", "7", "8", "9", "10", "Валет", "Дама", "Король", "Туз" };
  int values[] = { 2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10, 11 };

  int index = 0;

  for (int s = 0; s < 4; s++) {
    for (int r = 0; r < 13; r++) {
      deck[index].mast = mast[s];
      deck[index].rank = ranks[r];
      deck[index].value = values[r];
      index++;
    }
  }
}
