#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream in("Part-1_input.txt");

    if (!in) {
        cerr << "Error: Could not open input file\n";
        return 1;
    }

    unordered_map<long long, long long> freq;

    long long id;

    while (in >> id) {
        freq[id]++;
    }

    vector<pair<long long, long long>> by_freq;

    for (const auto& [val, count] : freq) {
        by_freq.push_back({count, val});
    }

    sort(by_freq.begin(), by_freq.end(),
         [](const auto& a, const auto& b) {
             if (a.first != b.first)
                 return a.first > b.first;

             return a.second < b.second;
         });

    if (by_freq.size() < 3) {
        cout << "Not enough unique IDs\n";
        return 0;
    }

    long long ans = 1;

    for (int i = 0; i < 3; i++) {
        ans *= by_freq[i].second;
    }

    cout << "Part 1: " << ans << '\n';

    return 0;
}
