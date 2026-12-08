```cpp
#include <iostream>
#include <string>
#include <cstdint>
using namespace std;

using ull = unsigned long long;

// Calculate string length after N steps
ull lengthAfterSteps(ull n, ull seedLength) {
    return seedLength + n * (n + 1) / 2;
}

// Find a character directly without generating the entire string
char getCharacter(ull pos, const string& seed) {

    ull seedLength = seed.size();

    while (pos >= seedLength) {

        // Binary search for the step that created this position
        ull low = 1, high = 2;

        while (lengthAfterSteps(high, seedLength) <= pos) {
            high *= 2;
        }

        while (low < high) {

            ull mid = low + (high - low) / 2;

            if (lengthAfterSteps(mid, seedLength) > pos) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        ull step = low;

        // Find position inside the newly appended section
        ull previousLength = lengthAfterSteps(step - 1, seedLength);

        ull offset = pos - previousLength;

        // Map back to the original string position
        pos = 2 * step - 2 - offset;
    }

    return seed[pos];
}

int main() {

    // Advent of Code 2026 - Day 8
    // Part 2: Word Pass

    string seed = "bvprqkfh";

    const ull passwordStart = 1316;
    const int passwordLength = 16;

    // Part 2 adds 100000000000000 to Password Start
    const ull actualStart = passwordStart + 100000000000000ULL;

    string password = "";

    // Calculate only the required characters
    for (int i = 0; i < passwordLength; i++) {

        password += getCharacter(actualStart - 1 + i, seed);
    }

    cout << "Part 2 Password: " << password << endl;

    return 0;
}
```
