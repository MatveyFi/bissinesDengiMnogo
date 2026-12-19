#include <iostream>
#include <string>
#include "blackjack.h"
#include "drill.h"
#include "game.h"
#include <ctime>
#include <windows.h>
using namespace std;

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, "ru_RU.UTF-8");
    srand((unsigned int)time(NULL));

    double balance = 1000.0;

    while (true) {
        system("cls");
        cout << "Ваш баланс: " << balance << " монет\n";
        cout << "==============================\n";
        cout << "Выберите игру\n"
             << "1.Black Jack\n"
             << "2.Drill\n"
             << "3.Russian Roulette\n"
             << "4.Выход\n";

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
                if (balance <= 0) {
                    cout << "На счету закончились деньги!\n";
                    system("pause");
                    break;
                }
                playBlackjack(balance);
                cout << "Текущий баланс: " << balance << "\nХотите продолжить (1-да, 2 - нет)\n";
                cin >> choice;
            }
        }
        else if (ch == 2) {
            drill(balance);
        }
        else if (ch == 3) {
            system("cls");
            russianRoulette(balance);
            system("cls");
        }
        else if (ch == 4) {
            return 0;
        }
    }
}
