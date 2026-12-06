```cpp
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <queue>
#include <unordered_set>
#include <algorithm>

using namespace std;

vector<vector<int>> graph;
vector<unordered_set<int>> adj;

void readInput() {
    ifstream file("input.txt");

    if (!file) {
        cerr << "Error: Cannot open input.txt\n";
        exit(1);
    }

    string line;
    int maxID = 0;

    vector<pair<int, int>> edges;

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);

        int id;
        char dash;

        ss >> id >> dash;

        maxID = max(maxID, id);

        string neighbors;
        getline(ss, neighbors);

        stringstream ns(neighbors);
        string value;

        while (getline(ns, value, ',')) {
            if (value.empty()) continue;

            int neighbor = stoi(value);

            edges.push_back({id, neighbor});

            maxID = max(maxID, neighbor);
        }
    }

    graph.resize(maxID + 1);
    adj.resize(maxID + 1);

    for (auto edge : edges) {
        int u = edge.first;
        int v = edge.second;

        graph[u].push_back(v);
        graph[v].push_back(u);

        adj[u].insert(v);
        adj[v].insert(u);
    }
}

vector<int> bfs(int start) {
    vector<int> dist(graph.size(), -1);

    queue<int> q;

    q.push(start);
    dist[start] = 0;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : graph[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    return dist;
}

int main() {
    readInput();

    // Step 1: Calculate distances from anchor lights.

    vector<int> d1 = bfs(1);
    vector<int> d2 = bfs(2);
    vector<int> d3 = bfs(3);

    int n = graph.size();

    // Step 2: Store coordinates.

    vector<pair<int, int>> coord(n, {-1, -1});

    vector<bool> assigned(n, false);

    queue<int> q;

    // Light 1 has fixed coordinates.

    coord[1] = {47, 30};
    assigned[1] = true;

    q.push(1);

    // Step 3: Identify four neighbors of light 1.

    vector<pair<int, int>> possible = {
        {48, 30},
        {46, 30},
        {47, 31},
        {47, 29}
    };

    for (int v : graph[1]) {

        for (auto p : possible) {

            int x = p.first;
            int y = p.second;

            int distance2 = abs(x - 29) + abs(y - 59);
            int distance3 = abs(x - 56) + abs(y - 35);

            if (d2[v] == distance2 &&
                d3[v] == distance3) {

                coord[v] = p;

                assigned[v] = true;

                q.push(v);

                break;
            }
        }
    }

    // Step 4: Propagate coordinates using square connections.

    while (!q.empty()) {

        int u = q.front();
        q.pop();

        int ux = coord[u].first;
        int uy = coord[u].second;

        for (int v : graph[u]) {

            if (assigned[v]) continue;

            bool found = false;
            bool conflict = false;

            pair<int, int> candidate;

            // Check already assigned neighbors of u.

            for (int w : graph[u]) {

                if (w == v || !assigned[w]) continue;

                // Find common neighbors of v and w,
                // excluding u.

                vector<int> common;

                for (int node : graph[v]) {

                    if (node != u && adj[w].count(node)) {
                        common.push_back(node);
                    }
                }

                pair<int, int> current;

                if (common.empty()) {

                    // Opposite directions.

                    current = {
                        2 * ux - coord[w].first,
                        2 * uy - coord[w].second
                    };

                } else {

                    // Perpendicular directions.

                    bool foundCommon = false;

                    for (int node : common) {

                        if (!assigned[node]) continue;

                        current = {
                            coord[node].first - coord[w].first + ux,
                            coord[node].second - coord[w].second + uy
                        };

                        foundCommon = true;
                        break;
                    }

                    if (!foundCommon) continue;
                }

                if (!found) {
                    candidate = current;
                    found = true;
                }
                else if (candidate != current) {
                    conflict = true;
                    break;
                }
            }

            if (found && !conflict) {

                coord[v] = candidate;

                assigned[v] = true;

                q.push(v);
            }
        }
    }

    // Step 5: Print coordinates of light 2026.

    if (!assigned[2026]) {
        cout << "Could not determine coordinates.\n";
        return 1;
    }

    cout << "Light 2026 Coordinates: "
         << coord[2026].first << ","
         << coord[2026].second << endl;

    return 0;
}
```
