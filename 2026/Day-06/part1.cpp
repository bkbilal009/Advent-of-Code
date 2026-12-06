```cpp
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

vector<vector<int>> graph;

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

    for (auto edge : edges) {
        int u = edge.first;
        int v = edge.second;

        graph[u].push_back(v);
        graph[v].push_back(u);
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

    int answer = -1;
    int minimumEccentricity = 1000000;

    for (int i = 1; i < graph.size(); i++) {

        if (graph[i].empty()) continue;

        vector<int> dist = bfs(i);

        int eccentricity = 0;

        for (int d : dist) {
            eccentricity = max(eccentricity, d);
        }

        if (eccentricity < minimumEccentricity) {
            minimumEccentricity = eccentricity;
            answer = i;
        }
    }

    cout << "Middle Light ID: " << answer << endl;

    return 0;
}
```
