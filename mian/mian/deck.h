#pragma once
#include <string>

using namespace std;

struct Card {
  string mast;
  string rank;  
  int value;    

  void createDeck(Card deck[]);
};
