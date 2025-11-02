// TestCase.h
#ifndef TESTCASE_H
#define TESTCASE_H

#include <string>
using namespace std;

class TestCase {
public:
    string input;
    string expectedOutput;

    TestCase(string inp, string exp) : input(inp), expectedOutput(exp) {}
};

#endif