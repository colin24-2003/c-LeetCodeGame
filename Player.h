// Player.h
#ifndef PLAYER_H
#define PLAYER_H

#include <string>
using namespace std;

class Player {
public:
    string name;
    int totalPoints;
    int questionsSolved;

    Player(string name) : name(name), totalPoints(0), questionsSolved(0) {}

    void addPoints(int points) {
        totalPoints += points;
    }

    void incrementQuestionsSolved() {
        questionsSolved++;
    }
};

#endif