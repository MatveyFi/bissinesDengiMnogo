#include "drill.h"
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include <conio.h>
#include <iomanip>
#include <sstream>

using namespace std;

const int WIDTH = 30;
const int CENTER = WIDTH / 2;

const char* DRILL[] = {
    "    ___    ",
    "   /   \\   ",
    "   |   |   ",
    "   |   |   ",
    "   |   |   ",
    "   |   |   ",
    "   |   |   ",
    "  /|   |\\  ",
    " / |   | \\ ",
    "/__|___|__\\",
    "   \\___/   ",
    "    \\ /    ",
    "     V     "
};
const int DRILL_H = 13;
const int DRILL_W = 11;

const char* BROKEN[] = {
    "  *  ___  *",
    "   \\/   \\  ",
    " *  |   |  ",
    "    |   | *",
    "  * |   |  ",
    "    |   |  ",
    "  . |   | o",
    " *  |   |  ",
    "    /|  |\\ ",
    " * / |  | \\",
    "  /__|__|__\\",
    " *   \\_/   ",
    "  .   X   :"
};
const int BROKEN_H = 13;

const int GAP = 3;

string fmt(float v, int p = 2) {
    ostringstream ss;
    ss << fixed << setprecision(p) << v;
    return ss.str();
}

float generateCrashPoint() {
    float r = (rand() % 10000) / 10000.0;
    if (r < 0.07) return 0.9;
    return max(0.9f, (float)(0.95 / (1.0 - r)));
}

void printArt(const char* const* art, int line, int height, int width, const string& suffix) {
    string row(WIDTH, ' ');
    if (art && line >= 0 && line < height) {
        int start = CENTER - width / 2;
        for (int i = 0; i < width; ++i) {
            int pos = start + i;
            if (pos >= 0 && pos < WIDTH) {
                row[pos] = art[line][i];
            }
        }
    }
    cout << row << suffix << endl;
}

int drill(double& balance) {
    float multiplier = 1.0;
    float crashPoint = 0.0;
    double bet = 0.0;
    bool running = false, crashed = false, won = false;
    int lastDepth = -1;

    string lastShownMult = "";
    int linesSinceMult = 0;

    system("cls");
    cout << "====================================================\n";
    cout << "                DRILL (Баланс: " << balance << ")\n";
    cout << "====================================================\n";
    cout << " [ENTER] Ставка и старт   [S] Забрать   [Q] Выход\n\n";

    while (true) {
        if (!running && !crashed && !won) {
            if (_kbhit()) {
                char key = _getch();
                if (key == 'q' || key == 'Q') return 0;
                if (key == 13) {
                    if (balance <= 0) {
                        cout << "\nНедостаточно средств! Нажмите Q для выхода в меню.\n";
                        continue;
                    }
                    cout << "\nВаш баланс: " << balance << " | Введите ставку: ";
                    while (true) {
                        cin >> bet;
                        if (bet > 0 && bet <= balance) break;
                        cout << "Неверная ставка! Введите от 1 до " << balance << ": ";
                    }
                    balance -= bet;

                    multiplier = 0.8;
                    crashPoint = generateCrashPoint();
                    running = true;
                    crashed = false;
                    won = false;
                    lastDepth = -1;
                    lastShownMult = "";
                    linesSinceMult = 0;
                    cout << "\n--- NEW MINE (Ставка: " << bet << ") ---\n";
                }
            }
            this_thread::sleep_for(chrono::milliseconds(30));
            continue;
        }

        if (running && !crashed) {
            if (_kbhit()) {
                char key = _getch();
                if (key == 'q' || key == 'Q') return 0;
                if (key == 's' || key == 'S') {
                    running = false;
                    won = true;
                }
            }

            if (running) {
                multiplier += multiplier * 0.03;
                if (multiplier >= crashPoint) {
                    multiplier = crashPoint;
                    crashed = true;
                    running = false;
                }
            }

            int depth = (int)((multiplier - 0.8) * 10.0);
            int period = DRILL_H + GAP;

            if (depth > lastDepth) {
                for (int d = lastDepth + 1; d <= depth; ++d) {
                    int phase = d % period;
                    if (phase < DRILL_H) {
                        string cur = fmt(multiplier);
                        string suffix;
                        if (cur != lastShownMult) {
                            suffix = "  " + cur + "x";
                            lastShownMult = cur;
                            linesSinceMult = 0;
                        }
                        else {
                            ++linesSinceMult;
                            if (linesSinceMult >= 3) {
                                suffix = "  " + cur + "x";
                                linesSinceMult = 0;
                            }
                        }

                        printArt(DRILL, phase, DRILL_H, DRILL_W, suffix);
                    }
                    else {
                        printArt(nullptr, -1, 0, 0, "");
                    }
                }
                lastDepth = depth;
            }

            if (crashed || won) {
                cout << "\n";
                if (crashed) {
                    for (int i = 0; i < BROKEN_H; ++i) {
                        string suffix = (i == BROKEN_H - 1) ? "  " + fmt(multiplier) + "x" : "";
                        printArt(BROKEN, i, BROKEN_H, DRILL_W, suffix);
                    }
                    cout << "\n  >>> DRILL BROKEN at " << fmt(crashPoint) << "x! Баланс: " << balance << " <<<\n";
                }
                else {
                    double win = bet * multiplier;
                    balance += win;
                    cout << "  >>> COLLECTED at " << fmt(multiplier) << "x! Выигрыш: +" << win << " | Баланс: " << balance << " <<<\n";
                }
                cout << " ENTER - бурить снова, Q - выход\n";
            }

            this_thread::sleep_for(chrono::milliseconds(60));
            continue;
        }

        if (crashed || won) {
            if (_kbhit()) {
                char key = _getch();
                if (key == 'q' || key == 'Q') return 0;
                if (key == 13) {
                    crashed = false;
                    won = false;
                    multiplier = 0.8;
                }
            }
            this_thread::sleep_for(chrono::milliseconds(30));
            continue;
        }
    }
    return 0;
}
