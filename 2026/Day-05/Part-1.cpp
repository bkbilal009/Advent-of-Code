// EXPECTED OUTPUT --> 27059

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

    set<ll> visited = {0};
    set<ll> current = {0};

    for (int i = 0; i < 3; i++) {
        set<ll> next;

        for (ll x : current) {
            for (auto btn : buttons) {
                next.insert(apply(x, btn));
            }
        }

        current = next;
        visited.insert(current.begin(), current.end());
    }

    ll ans = 0;

    for (ll x : visited)
        ans += x;

    cout << ans << endl;

    return 0;
}
