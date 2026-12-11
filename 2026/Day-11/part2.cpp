#include "common.h"
typedef pair<ll,ll> Iv;
const ll INF = (ll)1e18;
vector<Iv> norm(vector<Iv> v) {
    sort(v.begin(), v.end());
    vector<Iv> out;
    for (auto [l, h] : v) {
        if (l > h) continue;
        if (!out.empty() && l <= out.back().second + 1) out.back().second = max(out.back().second, h);
        else out.push_back({l, h});
    }
    return out;
}
void clip(const vector<Iv> &S, ll lo, ll hi, vector<Iv> &out) {
    for (auto [l, h] : S) { ll a = max(l, lo), b = min(h, hi); if (a <= b) out.push_back({a, b}); }
}
int main() {
    auto P = readProg();
    vector<Iv> S = {{2026, 2026}};
    for (int i = (int)P.size() - 1; i >= 0; i--) {
        auto &in = P[i];
        ll clo = -INF, chi = INF, nlo = 1, nhi = 0; // cond range, not-cond range
        if (in.op == '<') { chi = in.Y - 1; nlo = in.Y; nhi = INF; }
        if (in.op == '>') { clo = in.Y + 1; nlo = -INF; nhi = in.Y; }
        vector<Iv> T;
        for (auto [l, h] : S) T.push_back(in.add ? Iv{l - in.X, h - in.X} : Iv{in.X - h, in.X - l});
        vector<Iv> R;
        clip(T, clo, chi, R);
        clip(S, nlo, nhi, R);
        S = norm(R);
    }
    ll cnt = 0;
    for (auto [l, h] : S) cnt += h - l + 1;
    cout << cnt << "\n";
}
