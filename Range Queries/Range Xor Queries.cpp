// Problem: Range Xor Queries
// Problem Link: https://cses.fi/problemset/task/1650
// Approach: Prefix XOR array for O(1) range XOR queries.
// TC: O(n + q)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    vector<int> pref(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        int x; cin >> x;
        pref[i] = pref[i - 1] ^ x;
    }
    while (q--) {
        int a, b; cin >> a >> b;
        cout << (pref[b] ^ pref[a - 1]) << "\n";
    }
    return 0;
}
