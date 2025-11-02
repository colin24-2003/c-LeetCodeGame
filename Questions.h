// Questions.h
#ifndef QUESTIONS_H
#define QUESTIONS_H

#include <string>
#include <vector>
#include <iostream>
#include "TestCase.h"
using namespace std;

class Question {
public:
    int id;
    string title;
    string description;
    string difficulty;
    vector<TestCase> testCases;

    Question(int id, string title, string description, string difficulty)
        : id(id), title(title), description(description), difficulty(difficulty) {}

    void addTestCase(string input, string expectedOutput) {
        testCases.push_back(TestCase(input, expectedOutput));
    }

    void display() {
        cout << "\n=== Question " << id << ": " << title << " ===" << endl;
        cout << "Difficulty: " << difficulty << endl;
        cout << "\nDescription:" << endl;
        cout << description << endl;
        cout << "\nTest Cases:" << endl;
        for (size_t i = 0; i < testCases.size(); i++) {
            cout << "  Test " << (i + 1) << ": Input = \"" << testCases[i].input
                 << "\" | Expected = \"" << testCases[i].expectedOutput << "\"" << endl;
        }
        cout << endl;
    }
};

#endif
