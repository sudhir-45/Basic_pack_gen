#include "input_handling.h"
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

int read_int(const string &prompt, bool required)
{
    string line;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, line))
            return 0;
        if (line.empty() && !required)
            return 0;
        istringstream iss(line);
        int val;
        if (iss >> val)
            return val;
        cout << "Invalid input. Please enter a number.\n";
    }
}

int read_int_ranged(const string &prompt, int minVal, int maxVal)
{
    string line;
    int val;
    while (true)
    {
        cout << prompt;
        getline(cin, line);

        istringstream iss(line);
        if (iss >> val && val >= minVal && val <= maxVal)
            return val;

        cout << "Invalid input. Try again.\n";
    }
}
