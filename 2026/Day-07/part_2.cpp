#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <cmath>

using namespace std;

struct Equation {
    vector<pair<int, long double>> terms;
    long double valueX, valueY;
};

unordered_map<string, int> ids;
vector<Equation> equations;
int variableCount = 0;

int getIndex(const string& name) {
    if (!ids.count(name))
        ids[name] = variableCount++;

    return ids[name];
}

pair<long long, long long> parsePair(const string& s) {
    size_t pos = s.find(',');

    return {
        stoll(s.substr(0, pos)),
        stoll(s.substr(pos + 1))
    };
}

void addEquation(
    vector<pair<int, long double>> terms,
    long double x,
    long double y
) {
    equations.push_back({terms, x, y});
}

vector<long double> solve(bool isX) {
    vector<long double> diagonal(variableCount, 0);
    vector<long double> rhs(variableCount, 0);

    for (const auto& eq : equations) {
        long double value = isX ? eq.valueX : eq.valueY;

        for (auto [i, c] : eq.terms) {
            diagonal[i] += c * c;
            rhs[i] += c * value;
        }
    }

    for (auto& d : diagonal)
        if (d == 0) d = 1;

    auto multiply = [&](const vector<long double>& v) {
        vector<long double> result(variableCount, 0);

        for (const auto& eq : equations) {
            long double dot = 0;

            for (auto [i, c] : eq.terms)
                dot += c * v[i];

            for (auto [i, c] : eq.terms)
                result[i] += c * dot;
        }

        return result;
    };

    vector<long double> x(variableCount, 0);
    vector<long double> r = rhs;
    vector<long double> z(variableCount);
    vector<long double> p(variableCount);

    long double rz = 0;

    for (int i = 0; i < variableCount; i++) {
        z[i] = r[i] / diagonal[i];
        p[i] = z[i];
        rz += r[i] * z[i];
    }

    for (int iteration = 0; iteration < 20000; iteration++) {
        auto Ap = multiply(p);

        long double denominator = 0;

        for (int i = 0; i < variableCount; i++)
            denominator += p[i] * Ap[i];

        if (fabsl(denominator) < 1e-30L)
            break;

        long double alpha = rz / denominator;

        for (int i = 0; i < variableCount; i++) {
            x[i] += alpha * p[i];
            r[i] -= alpha * Ap[i];
        }

        long double newRz = 0;

        for (int i = 0; i < variableCount; i++) {
            z[i] = r[i] / diagonal[i];
            newRz += r[i] * z[i];
        }

        if (newRz < 1e-20L)
            break;

        long double beta = newRz / rz;

        for (int i = 0; i < variableCount; i++)
            p[i] = z[i] + beta * p[i];

        rz = newRz;
    }

    return x;
}

int main() {
    ifstream file("input.txt");

    if (!file) {
        cerr << "Cannot open input.txt\n";
        return 1;
    }

    string line;

    while (getline(file, line)) {
        stringstream ss(line);

        string name, is, type;

        if (!(ss >> name >> is >> type))
            continue;

        int a = getIndex(name);

        if (type == "at") {
            string position;
            ss >> position;

            auto [x, y] = parsePair(position);

            addEquation({{a, 1}}, x, y);
        }
        else if (type == "between") {
            string bName, andWord, cName;

            ss >> bName >> andWord >> cName;

            int b = getIndex(bName);
            int c = getIndex(cName);

            addEquation({
                { {a, 2}, {b, -1}, {c, -1} }
            }, 0, 0);
        }
        else {
            auto [dx, dy] = parsePair(type);

            string from, bName;
            ss >> from >> bName;

            int b = getIndex(bName);

            addEquation({
                { {a, 1}, {b, -1} }
            }, dx, dy);
        }
    }

    auto X = solve(true);
    auto Y = solve(false);

    int gg = ids["GG"];
    int dfvgmw = ids["DFVGMW"];

    long long answerX = llround(
        2 * X[gg] - X[dfvgmw]
    );

    long long answerY = llround(
        2 * Y[gg] - Y[dfvgmw]
    );

    cout << "Part 2: "
         << answerX << ","
         << answerY << "\n";

    return 0;
}
