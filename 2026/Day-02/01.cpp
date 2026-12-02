#include <iostream>
#include <fstream>
#include <string>
#include <array>

using namespace std;

int color_index(char ch) {
    switch (ch) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default:  return -1;
    }
}

long long solve_part1(const string& prog) {
    int pos = 0; // Starts at red ('r')
    long long dist = 0;

    for (char ch : prog) {
        int target = color_index(ch);
        if (target == -1) continue;

        int step = (target - pos + 6) % 6;
        if (step == 0) step = 6;

        dist += step;
        pos = target;
    }
    return dist;
}

long long solve_part2(const string& prog) {
    array<int, 6> counts{};
    int total = 0;

    for (char ch : prog) {
        int idx = color_index(ch);
        if (idx != -1) {
            counts[idx]++;
            total++;
        }
    }

    int pos = 0; // Starts at red ('r')
    long long dist = 0;

    for (int i = 0; i < total; ++i) {
        int best_step = -1;
        int best_target = -1;

        for (int target = 0; target < 6; ++target) {
            if (counts[target] > 0) {
                int step = (target - pos + 6) % 6;
                if (step == 0) step = 6;

                if (step > best_step) {
                    best_step = step;
                    best_target = target;
                }
            }
        }

        dist += best_step;
        counts[best_target]--;
        pos = best_target;
    }
    return dist;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream in("input.txt");
    if (!in) {
        cerr << "Error: Could not open input.txt\n";
        return 1;
    }

    string program;
    in >> program;

    cout << "Part 1: " << solve_part1(program) << "\n";
    cout << "Part 2: " << solve_part2(program) << "\n";

    return 0;
}
