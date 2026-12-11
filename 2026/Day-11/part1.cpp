#include "common.h"
int main() {
    auto P = readProg();
    ll acc = 2026;
    for (auto &in : P) {
        if (in.op == '<' && !(acc < in.Y)) continue;
        if (in.op == '>' && !(acc > in.Y)) continue;
        acc = in.add ? acc + in.X : in.X - acc;
    }
    cout << acc << "\n";
}
