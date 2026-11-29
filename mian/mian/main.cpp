#include <iostream>
#include <string>
#include"blackjack.h"
#include <ctime>
using namespace std;

int main(){
	while (true) {
		srand(time(NULL));
		playBlackjack();
	}
}