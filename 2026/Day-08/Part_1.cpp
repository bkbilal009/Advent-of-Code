```cpp
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {
    // Advent of Code 2026 - Day 8
    // Part 1: Word Pass

    string seed = "bvprqkfh";

    const long long passwordStart = 1316;
    const int passwordLength = 16;

    string s = seed;

    long long step = 1;
    long long targetLength = passwordStart + passwordLength - 1;

    // Extend the string until it contains the password
    while (s.size() < targetLength) {

        // Extract step characters starting from position step
        string part = s.substr(step - 1, step);

        // Reverse the extracted characters
        reverse(part.begin(), part.end());

        // Append reversed characters
        s += part;

        step++;
    }

    // Extract the required password (1-based indexing)
    string password = s.substr(passwordStart - 1, passwordLength);

    cout << "Part 1 Password: " << password << endl;

    return 0;
}
```
