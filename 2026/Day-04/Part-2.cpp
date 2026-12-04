#include <iostream>
#include <vector>
#include <string>
using namespace std;

int findMinimumLength(const string& barcode) {
    int n = barcode.size();

    for (int k = 1; k <= n; k++) {
        vector<char> seen(k, '?');
        bool valid = true;

        for (int i = 0; i < n; i++) {
            if (barcode[i] == '?')
                continue;

            int index = i % k;

            if (seen[index] == '?') {
                seen[index] = barcode[i];
            }
            else if (seen[index] != barcode[i]) {
                valid = false;
                break;
            }
        }

        if (valid)
            return k;
    }

    return n;
}

int main() {
    string line;
    string barcode;

    while (getline(cin, line)) {
        for (char ch : line) {
            if (ch != ' ' && ch != '\t' &&
                ch != '\r' && ch != '\n') {
                barcode += ch;
            }
        }
    }

    cout << findMinimumLength(barcode) << endl;

    return 0;
}
