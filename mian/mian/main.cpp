#include <iostream>
#include <string>
#include "blackjack.h"
#include "drill.h"
#include "game.h"
#include <ctime>
#include <windows.h>
using namespace std;

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
start:;
    cout << "Выберите игру" << endl << "1.Black Jack" << endl << "2.Drill" << endl << "3.Russian Roulette" << endl << "4.Выход" << endl;
    int ch = 0;
    while (ch != 1 && ch != 2 && ch != 3 && ch != 4) {
        cin >> ch;
        if (ch != 1 && ch != 2 && ch != 3 && ch != 4) {
            cout << "Некорректное число" << endl;
        }
    }
    if (ch == 1) {
        int choice = 1;
        while (choice == 1) {
            srand((unsigned int)time(NULL));
            playBlackjack();
            cout << "Хотите продолжить (1-да, 2 - нет)\n";
            cin >> choice;
        }
    }
    else if (ch == 2) {
        drill();
    }
    else if (ch == 3) {
        system("cls");
        russianRoulette();
        system("cls");
    }
    else if (ch == 4) {
        return 0;
    }
    goto start;
}
