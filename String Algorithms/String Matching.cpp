// Problem: String Matching
// Problem Link: https://cses.fi/problemset/task/1753
// Approach: KMP prefix function matching pattern against text
// TC: O(n + m)
// SC: O(m)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string t, p;
    cin >> t >> p;
    int m = (int)p.size();

    vector<int> pi(m, 0);
    for (int i = 1, j = 0; i < m; ++i) {
        while (j > 0 && p[i] != p[j]) j = pi[j - 1];
        if (p[i] == p[j]) ++j;
        pi[i] = j;
    }

    int ans = 0;
    for (int i = 0, j = 0; i < (int)t.size(); ++i) {
        while (j > 0 && t[i] != p[j]) j = pi[j - 1];
        if (t[i] == p[j]) ++j;
        if (j == m) {
            ++ans;
            j = pi[j - 1];
        }
    }

    cout << ans << '\n';
    return 0;
}
