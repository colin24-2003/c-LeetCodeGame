// main.cpp
#include <iostream>
#include <string>
#include "Game.h"
using namespace std;

int main() {
    string playerName;
    cout << "Enter your name: ";
    getline(cin, playerName);

    Game game(playerName);

    // Create Two Sum question
    Question twoSum(1, "Two Sum",
        "Given an array of integers nums and an integer target,\n"
        "return indices of the two numbers that add up to target.\n\n"
        "Example:\n"
        "  Input: nums = [2,7,11,15], target = 9\n"
        "  Output: [0,1]\n"
        "  Explanation: nums[0] + nums[1] = 2 + 7 = 9\n\n"
        "Write a function that solves this problem.",
        "Easy");
    twoSum.addTestCase("[2,7,11,15], target=9", "[0,1]");

    Question reverseString(2, "Reverse String",
        "Write a function that reverses a string.\n\n"
        "Example:\n"
        "  Input: \"hello\"\n"
        "  Output: \"olleh\"\n\n"
        "Write a function that takes a string and returns it reversed.",
        "Easy");
    reverseString.addTestCase("hello", "olleh");

    Question palindrome(3, "Valid Palindrome",
        "Given a string, determine if it is a palindrome.\n"
        "A palindrome reads the same forwards and backwards.\n\n"
        "Example:\n"
        "  Input: \"racecar\"\n"
        "  Output: true\n\n"
        "Write a function that checks if a string is a palindrome.",
        "Easy");
    palindrome.addTestCase("racecar", "true");

    game.questions.push_back(twoSum);
    game.questions.push_back(reverseString);
    game.questions.push_back(palindrome);

    game.start();

    // Main game loop
    for (size_t i = 0; i < game.questions.size(); i++) {
        game.displayQuestion();

        // Read multi-line code input
        string code = game.readMultilineInput();

        cout << "\n---------------------------------------------------" << endl;
        cout << "Code submitted! Running tests..." << endl;

        game.submitAnswer(code);
        game.displayScore();

        if (i < game.questions.size() - 1) {
            cout << "\nPress Enter to continue to next question...";
            cin.ignore();
        }

        game.nextQuestion();
    }

    game.endGame();

    return 0;
}