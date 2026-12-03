#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <utility>

using namespace std;

int main() {
    ifstream infile("input.txt");
    if (!infile) {
        cerr << "Error: Could not open input.txt" << endl;
        return 1;
    }

    vector<string> grid;
    string line;
    while (getline(infile, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!line.empty()) {
            grid.push_back(line);
        }
    }

    int R = grid.size();
    int C = R > 0 ? grid[0].size() : 0;

    vector<pair<int, int>> trees;
    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            if (grid[r][c] == '#') {
                trees.push_back({r, c});
            }
        }
    }

    auto has_tree = [&](int r, int c) -> bool {
        return r >= 0 && r < R && c >= 0 && c < C && grid[r][c] == '#';
