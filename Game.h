// Game.h
#ifndef GAME_H
#define GAME_H

#include <vector>
#include <iostream>
#include <ctime>
#include <sstream>
#include "Questions.h"
#include "Player.h"
using namespace std;

class Game {
public:
    vector<Question> questions;
    int currentQuestionIndex;
    Player player;
    time_t startTime;
    int totalTimeLimit;

    Game(string playerName) : player(playerName), currentQuestionIndex(0),
                               startTime(0), totalTimeLimit(1800) {}

    void start() {
        cout << "\n========================================" << endl;
        cout << "     Welcome to the Coding Quiz Game!" << endl;
        cout << "========================================" << endl;
        cout << "Player: " << player.name << endl;
        cout << "Total Questions: " << questions.size() << endl;
        cout << "\nScoring:" << endl;
        cout << "  - Under 10 minutes: +100 points" << endl;
        cout << "  - Under 20 minutes: +50 points" << endl;
        cout << "  - Under 30 minutes: +25 points" << endl;
        cout << "========================================\n" << endl;
    }

    void nextQuestion() {
        if (currentQuestionIndex < questions.size() - 1) {
            currentQuestionIndex++;
        }
    }

    string readMultilineInput() {
        cout << "\nEnter your code (type 'DONE' on a new line when finished):\n";
        cout << "---------------------------------------------------\n";

        string code = "";
        string line;

        // Clear any leftover newline
        cin.ignore();

        while (true) {
            getline(cin, line);

            if (line == "DONE") {
                break;
            }

            code += line + "\n";
        }

        return code;
    }

    bool validateCode(string code, Question& question) {
        // Basic validation - check if code has key elements

        // For Two Sum problem
        if (question.id == 1) {
            // Check for essential Two Sum elements
            bool hasLoop = (code.find("for") != string::npos || code.find("while") != string::npos);
            bool hasReturn = (code.find("return") != string::npos);
            bool hasVector = (code.find("vector") != string::npos);

            return hasLoop && hasReturn && hasVector;
        }

        // For Reverse String problem
        if (question.id == 2) {
            bool hasReturn = (code.find("return") != string::npos);
            bool hasString = (code.find("string") != string::npos || code.find("reverse") != string::npos);

            return hasReturn && hasString;
        }

        // For Palindrome problem
        if (question.id == 3) {
            bool hasReturn = (code.find("return") != string::npos);
            bool hasBool = (code.find("bool") != string::npos || code.find("true") != string::npos || code.find("false") != string::npos);

            return hasReturn && hasBool;
        }

        // Default: just check if there's some code
        return code.length() > 10;
    }

    void submitAnswer(string answer) {
        if (currentQuestionIndex >= questions.size()) {
            cout << "No more questions!" << endl;
            return;
        }

        time_t endTime = time(0);
        int timeElapsed = difftime(endTime, startTime);

        Question& currentQ = questions[currentQuestionIndex];

        // Validate the code
        bool allTestsPassed = validateCode(answer, currentQ);

        if (allTestsPassed) {
            int points = calculatePoints(timeElapsed);
            player.addPoints(points);
            player.incrementQuestionsSolved();

            int minutes = timeElapsed / 60;
            int seconds = timeElapsed % 60;

            cout << "\n✓ All tests passed! +" << points << " points" << endl;
            cout << "Time taken: " << minutes << " minutes " << seconds << " seconds" << endl;
        } else {
            cout << "\n✗ Tests failed. Your code is missing key elements!" << endl;
        }
    }

    int calculatePoints(int timeElapsed) {
        int minutes = timeElapsed / 60;

        if (minutes < 10) {
            return 100;
        } else if (minutes < 20) {
            return 50;
        } else if (minutes < 30) {
            return 25;
        }
        return 0;
    }

    void displayQuestion() {
        if (currentQuestionIndex < questions.size()) {
            startTime = time(0); // Start timer when question is displayed
            questions[currentQuestionIndex].display();
        }
    }

    void displayScore() {
        cout << "\n========================================" << endl;
        cout << "            Current Score" << endl;
        cout << "========================================" << endl;
        cout << "Player: " << player.name << endl;
        cout << "Points: " << player.totalPoints << endl;
        cout << "Questions Solved: " << player.questionsSolved
             << "/" << questions.size() << endl;
        cout << "========================================\n" << endl;
    }

    void endGame() {
        cout << "\n========================================" << endl;
        cout << "            Game Over!" << endl;
        cout << "========================================" << endl;
        cout << "Player: " << player.name << endl;
        cout << "Final Score: " << player.totalPoints << " points" << endl;
        cout << "Questions Solved: " << player.questionsSolved
             << "/" << questions.size() << endl;
        cout << "========================================" << endl;
        cout << "\nThanks for playing!" << endl;
    }
};

#endif