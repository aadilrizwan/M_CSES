// Problem: String Functions
// Problem Link: https://cses.fi/problemset/task/2107
// Approach: Linear-time Z-algorithm and KMP prefix function
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = (int)s.size();

    vector<int> z(n, 0);
    for (int i = 1, l = 0, r = 0; i < n; ++i) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] - 1 > r) {
            l = i;
            r = i + z[i] - 1;
        }
    }

    vector<int> pi(n, 0);
    for (int i = 1, j = 0; i < n; ++i) {
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }

    for (int i = 0; i < n; ++i) {
        if (i) cout << ' ';
        cout << z[i];
    }
    cout << '\n';
    for (int i = 0; i < n; ++i) {
        if (i) cout << ' ';
        cout << pi[i];
    }
    cout << '\n';
    return 0;
}
