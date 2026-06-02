#ifndef PLAYER_H
#define PLAYER_H

#include <bits/stdc++.h>
using namespace std;

class Player {
    string name;

public:
    Player() {}

    void setName(const string& playerName) {
        name = playerName;
    }

    string getName() const {
        return name;
    }
    int getHighScore() {
        ifstream fin;
        fin.open("scores.txt");
        
        string pname;
        int score;
        while (fin >> pname >> score) {
            if (pname == name) {
                fin.close();
                return score;
            }
        }
        fin.close();
        throw runtime_error("No saved data found for this player.");
    }

    void saveHighScore(int newScore) {
        ifstream fin;
        fin.open("scores.txt");
        ofstream fout;
        fout.open("temp.txt");
        bool updated = false;

        if(fin) {
            string pname;
            int score;
            while (fin >> pname >> score){
                if (pname == name) {
                    if (newScore > score) {
                        fout << pname << " " << newScore << endl;
                    } else {
                        fout << pname << " " << score << endl;
                    }
                    updated = true;
                } else {
                    fout << pname << " " << score << endl;
                }
            }
            fin.close();
            fout.close();
            remove("scores.txt");
            rename("temp.txt", "scores.txt");
        } else {
            fout.close();
            fout.open("scores.txt");
            fout << name << " " << newScore << endl;
            fout.close();
            return;
        }
        if (!updated) {
            ofstream fout;
            fout.open("scores.txt", ios::app);
            fout << name << " " << newScore << endl;
            fout.close();
        }
    }
};

#endif
