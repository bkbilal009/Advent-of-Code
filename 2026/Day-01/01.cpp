#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream in("input.txt");
    if (!in) {
        cerr << "Error: Could not open input.txt\n";
        return 1;
    }

    unordered_map<long long, long long> freq;
    long long id;
    while (in >> id) {
        freq[id]++;
    }

    // Sort by frequency (descending) for Part 1: product of top 3 most common IDs
    vector<pair<long long, long long>> by_freq;
    by_freq.reserve(freq.size());
    for (const auto& [val, count] : freq) {
        by_freq.push_back({count, val});
    }

    sort(by_freq.begin(), by_freq.end(), [](const auto& a, const auto& b) {
        if (a.first != b.first) return a.first > b.first;
        return a.second < b.second;
    });

    long long part1 = by_freq[0].second * by_freq[1].second * by_freq[2].second;

    // Sort by frequency (ascending) for Part 2: product of 3 least common IDs
    sort(by_freq.begin(), by_freq.end(), [](const auto& a, const auto& b) {
        if (a.first != b.first) return a.first < b.first;
        return a.second < b.second;
    });

    long long part2 = by_freq[0].second * by_freq[1].second * by_freq[2].second;

    cout << "Part 1: " << part1 << "\n";
    cout << "Part 2: " << part2 << "\n";

    return 0;
}
