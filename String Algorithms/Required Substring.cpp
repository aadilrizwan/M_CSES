// Problem: Required Substring
// Problem Link: https://cses.fi/problemset/task/1112
// Approach: DP over KMP automaton states with absorbing match state
// TC: O(n * m * 26)
// SC: O(m * 26)

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string p;
    cin >> n >> p;
    int m = (int)p.size();

    vector<int> pi(m, 0);
    for (int i = 1, j = 0; i < m; ++i) {
        while (j > 0 && p[i] != p[j]) j = pi[j - 1];
        if (p[i] == p[j]) ++j;
        pi[i] = j;
    }

    vector<array<int, 26>> nxt(m + 1);
    for (int st = 0; st < m; ++st) {
        for (int c = 0; c < 26; ++c) {
            char ch = char('A' + c);
            if (st > 0 && ch != p[st]) {
                nxt[st][c] = nxt[pi[st - 1]][c];
            } else {
                nxt[st][c] = st + (ch == p[st]);
            }
        }
    }
    nxt[m].fill(m);

    vector<int> dp(m + 1, 0), ndp(m + 1, 0);
    dp[0] = 1;
    for (int len = 0; len < n; ++len) {
        fill(ndp.begin(), ndp.end(), 0);
        for (int st = 0; st <= m; ++st) {
            if (!dp[st]) continue;
            for (int c = 0; c < 26; ++c) {
                int ns = nxt[st][c];
                ndp[ns] += dp[st];
                if (ndp[ns] >= MOD) ndp[ns] -= MOD;
            }
        }
        swap(dp, ndp);
    }

    cout << dp[m] << '\n';
    return 0;
}
