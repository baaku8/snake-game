#include <bits/stdc++.h>
#include <conio.h>
#include <windows.h>
#include "player.cpp"
#include "snakegame.cpp"

using namespace std;

void showMenu() {
    cout << "==============================" << endl;
    cout << "         SNAKE GAME           " << endl;
    cout << "==============================" << endl;
    cout << "\nInstructions:" << endl;
    cout << " - Use the arrows to move the snake." << endl;
    cout << " - Eat food (O) to grow." << endl;
    cout << " - Avoid walls, yourself, and obstacles (#)." << endl;
    cout << " - Game ends if you collide with any of those." << endl<<endl;
    cout << "1. New Game" << endl;
    cout << "2. Continue Game" << endl;
    cout << "3. Display Highest Score" << endl;
    cout << "4. Exit" << endl;
    cout << "Choose an option: ";
}

int main() {
    Player player;
    string name;
    char choice;
    bool req = false;

    while (!req) {
        system("cls");
        showMenu();
        cin>>choice;

        switch (choice) {
            case '1': {
                cout << "\nEnter your name: ";
                cin >> name;
                player.setName(name);

                Board board(&player);
                while (board.update()) {
                    board.getInput();
                    board.draw();
                    Sleep(max(50, 200 - board.getScore() * 20));
                }
                board.gameOverScreen();
                break;
            }
            case '2': {
                cout << "\nEnter your name: ";
                cin >> name;
                player.setName(name);

                try {
                    int hs = player.getHighScore();
                    cout << "\nWelcome back, " << name <<'\n' << "Your previous high score: " << hs << "\n";
                    cout<<"Game starts in 3 sec..."<<'\n';
                    Sleep(3000);
                    Board board(&player);
                    while (board.update()) {
                        board.getInput();
                        board.draw();
                        Sleep(max(50, 200 - board.getScore() * 20));
                    }
                    
                    board.gameOverScreen();
                }
                catch (const runtime_error& e) {
                    cout << "\n" << e.what() << "\n"<< "Please start a New Game first.\n";
                }
                break;
            }
            case '3': {
                cout << "\nEnter your name: ";
                cin >> name;
                player.setName(name);

                try {
                    int hs = player.getHighScore();
                    cout << "\nHighest score for " << name << ": " << hs << "\n";
                }
                catch (const runtime_error& e) {
                    cout << "\n" << e.what() << "\n"<< "Please start a New Game first.\n";
                }
                break;
            }
            case '4': {
                req = true;
                break;
            }
            default: {
                cout << "\nInvalid selection. Please choose 1-4.\n";
            }
        }

        if (!req) {
            cout << "\nPress any key to return to menu...";
            getch();  
        }
    }

    cout << "\nGoodbye!\n";
}
