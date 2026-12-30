// Problem: Permuted Binary Strings
// Problem Link: https://cses.fi/problemset/task/3228
// Approach: Query bit masks of indices (0..n-1) for each bit 0..9 to reconstruct a_i directly.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> ans(n, 0);
    for (int b = 0; (1 << b) < n; ++b) {
        string q(n, '0');
        for (int i = 0; i < n; ++i) {
            if ((i >> b) & 1) q[i] = '1';
        }
        cout << "? " << q << endl;
        string resp;
        if (!(cin >> resp)) return 0;
        for (int j = 0; j < n; ++j) {
            if (resp[j] == '1') ans[j] |= (1 << b);
        }
    }

    cout << '!';
    for (int j = 0; j < n; ++j) cout << ' ' << (ans[j] + 1);
    cout << endl;
    return 0;
}
