// EXPECTED OUTPUT --> 41879145

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Button {
    string type;
    int a, b;
};

ll apply(ll x, Button btn) {
    if (btn.type == "bksp")
        return x / 10;

    if (btn.type == "digit")
        return x == 0 ? btn.a : x * 10 + btn.a;

    if (btn.type == "mul")
        return x * btn.a;

    if (btn.type == "div")
        return x / btn.a;

    if (btn.type == "oct") {
        if (x == 0) return 0;

        ll result = 0, place = 1;

        while (x > 0) {
            result += (x % 8) * place;
            place *= 10;
            x /= 8;
        }

        return result;
    }

    if (btn.type == "rep") {
        string s = to_string(x);

        for (char &c : s) {
            if (c == '0' + btn.a)
                c = '0' + btn.b;
        }

        return stoll(s);
    }

    return x;
}

int main() {
    vector<Button> buttons = {
        {"bksp", 0, 0},
        {"digit", 9, 0},
        {"oct", 0, 0},
        {"mul", 6, 0},
        {"digit", 8, 0},
        {"div", 2, 0},
        {"mul", 7, 0},
        {"rep", 1, 9},
        {"rep", 0, 5}
    };

    vector<bool> visited(10000, false);

    queue<int> q;

    visited[0] = true;
    q.push(0);

    while (!q.empty()) {
        int x = q.front();
        q.pop();

        for (auto btn : buttons) {
            ll y = apply(x, btn);

            if (y > 9999)
                y = x;

            if (!visited[y]) {
                visited[y] = true;
                q.push(y);
            }
        }
    }

    ll ans = 0;

    for (int i = 0; i < 10000; i++) {
        if (visited[i])
            ans += i;
    }

    cout << ans << endl;

    return 0;
}
