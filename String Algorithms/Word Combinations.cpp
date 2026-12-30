// Problem: Word Combinations
// Problem Link: https://cses.fi/problemset/task/1731
// Approach: Trie of dictionary words with backward DP over string suffixes
// TC: O(sum(|w|) + n^2)
// SC: O(sum(|w|) * 26 + n)

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int k;
    cin >> s >> k;
    int n = (int)s.size();

    vector<array<int, 26>> trie;
    vector<bool> is_end;
    trie.reserve(1000005);
    is_end.reserve(1000005);
    trie.emplace_back();
    trie[0].fill(-1);
    is_end.push_back(false);

    for (int i = 0; i < k; ++i) {
        string w;
        cin >> w;
        int u = 0;
        for (char ch : w) {
            int c = ch - 'a';
            if (trie[u][c] == -1) {
                trie[u][c] = (int)trie.size();
                trie.emplace_back();
                trie.back().fill(-1);
                is_end.push_back(false);
            }
            u = trie[u][c];
        }
        is_end[u] = true;
    }

    vector<int> dp(n + 1, 0);
    dp[n] = 1;
    for (int i = n - 1; i >= 0; --i) {
        int u = 0;
        long long ways = 0;
        for (int j = i; j < n; ++j) {
            int c = s[j] - 'a';
            u = trie[u][c];
            if (u == -1) break;
            if (is_end[u]) {
                ways += dp[j + 1];
                if (ways >= MOD) ways -= MOD;
            }
        }
        dp[i] = (int)ways;
    }

    cout << dp[0] << '\n';
    return 0;
}
