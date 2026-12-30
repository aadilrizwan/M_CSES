// Problem: Finding Periods
// Problem Link: https://cses.fi/problemset/task/1733
// Approach: Each border length k yields period n - k via KMP prefix function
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

    vector<int> pi(n, 0);
    for (int i = 1, j = 0; i < n; ++i) {
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }

    vector<int> periods;
    for (int k = pi[n - 1]; k > 0; k = pi[k - 1]) {
        periods.push_back(n - k);
    }
    periods.push_back(n);

    for (int i = 0; i < (int)periods.size(); ++i) {
        if (i) cout << ' ';
        cout << periods[i];
    }
    cout << '\n';
    return 0;
}
