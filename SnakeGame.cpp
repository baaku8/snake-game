#ifndef SNAKEGAME_H
#define SNAKEGAME_H

#include <bits/stdc++.h>
#include <conio.h>
#include <windows.h>
#include "player.cpp"

using namespace std;

#define SOUND_EAT 400
#define SOUND_GAME_OVER 400
#define MAX_LENGTH 1000

const char DIR_UP = 'U';
const char DIR_DOWN = 'D';
const char DIR_LEFT = 'L';
const char DIR_RIGHT = 'R';

int consoleWidth, consoleHeight;

void gotoxy(int x, int y) {
    COORD coord; //COORD is a structure defined in Windows API <windows.h>
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord); 
    //STD_OUTPUT_HANDLE->I want the handle for the standard output, i.e., the console screen
    //GetStdHandle(...)->Returns a handle (a kind of reference) to one of the standard I/O streams: i/p,o/p,error
    //SetConsoleCursorPosition->It sets the cursor's position in the console window to the coordinates you specify
}

void initScreen() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi; 
    //A structure (csbi) that will hold various pieces of information about the console screen, including size and cursor position
    //Defined in <windows.h>.
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    //This fills the csbi struct with info about the current console buffer including window size, buffer size, etc
    
    consoleHeight = (csbi.srWindow.Bottom - csbi.srWindow.Top + 1) / 1.5;
    consoleWidth = (csbi.srWindow.Right - csbi.srWindow.Left + 1) / 1.5;
}

class Point {
public:
    int xCoord;
    int yCoord;
    Point() {}
    Point(int x, int y) : xCoord(x), yCoord(y) {}
};

class GameEntity {
public:
    virtual void draw() = 0;
    //Any class that inherits from GameEntity must implement its own version of draw()
    //The = 0 part meansthat this function has no definition here it’s just a placeholder
    virtual ~GameEntity() {}
    //When we delete an object via a base class pointer, only the base class destructor is called unless the destructor is marked virtual
    //A virtual destructor ensures C++ uses runtime polymorphism 
};

class Food : public GameEntity {
public:
    Point position;
    Food() {
        respawn();
    }

    void respawn() {
        position = Point((rand() %(consoleWidth - 4)) + 2,( rand() % (consoleHeight - 4)) + 2);
    }

    void draw() override {
        gotoxy(position.xCoord, position.yCoord);
        cout << 'O';
    }
};

class Obstacle : public GameEntity {
public:
    vector<Point> obstacles;

    Obstacle(int count = 5) {
        for (int i = 0; i < count; i++) {
            Point obs(rand() % (consoleWidth - 4) + 1, rand() % (consoleHeight - 4) + 1);
            obstacles.push_back(obs);
        }
    }

    void draw() override {
        for (auto& obs : obstacles) {//pass by reference
            gotoxy(obs.xCoord, obs.yCoord);
            cout << '#';
        }
    }

    bool isColliding(Point p) {
        for (auto& obs : obstacles) {
            if (obs.xCoord == p.xCoord && obs.yCoord == p.yCoord)
                return true;
        }
        return false;
    }
};

class Snake : public GameEntity {
    int length;
    char direction;

public:
    Point body[MAX_LENGTH];

    Snake(int x, int y) {
        length = 5;
        direction = DIR_RIGHT;

        for (int i = 0; i < length; i++) {
            body[i] = Point(x - i, y);
        }
    }
    void changeDirection(char newDirection) {
        if (newDirection == DIR_UP && direction != DIR_DOWN) direction = newDirection;
        else if (newDirection == DIR_DOWN && direction != DIR_UP) direction = newDirection;
        else if (newDirection == DIR_LEFT && direction != DIR_RIGHT) direction = newDirection;
        else if (newDirection == DIR_RIGHT && direction != DIR_LEFT) direction = newDirection;
    }

    bool move(Point food) {
        for (int i = length - 1; i > 0; i--) {
            body[i] = body[i - 1];
        }

        switch (direction) {
        case DIR_UP: body[0].yCoord--; break;
        case DIR_DOWN: body[0].yCoord++; break;
        case DIR_LEFT: body[0].xCoord--; break;
        case DIR_RIGHT: body[0].xCoord++; break;
        }

        if (body[0].xCoord <= 0 || body[0].xCoord >= consoleWidth - 1 ||
            body[0].yCoord <= 0 || body[0].yCoord >= consoleHeight - 1)
            return false;

        for (int i = 1; i < length; i++) {
            if (body[0].xCoord == body[i].xCoord && body[0].yCoord == body[i].yCoord)
                return false;
        }

        if (food.xCoord == body[0].xCoord && food.yCoord == body[0].yCoord) {
            body[length] = Point(body[length - 1].xCoord, body[length - 1].yCoord);
            length++;
        }

        return true;
    }

    int getLength() {
        return length;
    }

    void draw() override {
        for (int i = 0; i < length; i++) {
            gotoxy(body[i].xCoord, body[i].yCoord);
            if (i == 0)
                cout << 'O';
            else
                cout << 'X';
        }
    }
};

class Board {
    Snake* snake;
    Food* food;
    Obstacle* obstacle;
    vector<GameEntity*> entities;
    int score;
    Player* player;

public:
    Board(Player* p) {   //player specific board
        initScreen();
        player = p;
        snake = new Snake(10, 10);
        food = new Food();
        obstacle = new Obstacle(5);

        entities.push_back(snake);
        entities.push_back(food);
        entities.push_back(obstacle);
        score = 0;
    }

    void displayCurrentScore() {
        gotoxy(consoleWidth / 2 - 10, 0);
        cout << "Score: " << score;
    }

    void drawBorders() {
        for (int i = 0; i < consoleWidth; i++) {
            gotoxy(i, 0); cout << "-";
            gotoxy(i, consoleHeight - 1); cout << "-";
        }

        for (int i = 0; i < consoleHeight; i++) {
            gotoxy(0, i); cout << "|";
            gotoxy(consoleWidth - 1, i); cout << "|";
        }
    }

    void draw() {
        system("cls");
        drawBorders();
        for (GameEntity* e : entities)
            e->draw();
        displayCurrentScore();
    }

    bool update() {
        bool alive = snake->move(food->position);
        if (!alive) return false;

        if (obstacle->isColliding(snake->body[0]))
            return false;

        if (food->position.xCoord == snake->body[0].xCoord &&
            food->position.yCoord == snake->body[0].yCoord) {
            score++;
            food->respawn();
        }

        return true;
    }

    void getInput() {
        if (kbhit()) {
            int key = getch();
            if (key == 0 || key == 224) {
                int ch = getch();
                switch (ch) {
                case 72: snake->changeDirection(DIR_UP); break;
                case 80: snake->changeDirection(DIR_DOWN); break;
                case 75: snake->changeDirection(DIR_LEFT); break;
                case 77: snake->changeDirection(DIR_RIGHT); break;
                }
            }
        }
    }
    int getScore() { 
        return score;
    }

    void gameOverScreen() {
        system("cls");
        Beep(SOUND_GAME_OVER, 500);
        cout << "\nGame Over!" << endl;
        cout << "Final Score: " << score << endl;
        if (player)
            player->saveHighScore(score);
    }

    ~Board() {
        delete snake;
        delete food;
        delete obstacle;
    }
};

#endif