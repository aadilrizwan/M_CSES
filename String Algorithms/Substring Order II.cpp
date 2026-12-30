// Problem: Substring Order II
// Problem Link: https://cses.fi/problemset/task/2109
// Approach: Suffix Automaton DAG weighted by endpos counts and greedy lexicographical walk
// TC: O(n * 26)
// SC: O(n * 26)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    long long k;
    cin >> s >> k;
    int n = (int)s.size();
    int max_st = 2 * n + 5;

    vector<array<int, 26>> nxt(max_st);
    vector<int> len(max_st, 0), link(max_st, -1);
    vector<long long> occ(max_st, 0);
    nxt[0].fill(-1);
    int sz = 1, last = 0;

    for (char ch : s) {
        int c = ch - 'a';
        int cur = sz++;
        nxt[cur].fill(-1);
        len[cur] = len[last] + 1;
        occ[cur] = 1;
        int p = last;
        while (p != -1 && nxt[p][c] == -1) {
            nxt[p][c] = cur;
            p = link[p];
        }
        if (p == -1) {
            link[cur] = 0;
        } else {
            int q = nxt[p][c];
            if (len[p] + 1 == len[q]) {
                link[cur] = q;
            } else {
                int clone = sz++;
                len[clone] = len[p] + 1;
                nxt[clone] = nxt[q];
                link[clone] = link[q];
                occ[clone] = 0;
                while (p != -1 && nxt[p][c] == q) {
                    nxt[p][c] = clone;
                    p = link[p];
                }
                link[q] = link[cur] = clone;
            }
        }
        last = cur;
    }

    vector<int> cnt(n + 1, 0), order(sz);
    for (int i = 0; i < sz; ++i) ++cnt[len[i]];
    for (int i = 1; i <= n; ++i) cnt[i] += cnt[i - 1];
    for (int i = 0; i < sz; ++i) order[--cnt[len[i]]] = i;

    for (int i = sz - 1; i >= 1; --i) {
        int u = order[i];
        occ[link[u]] += occ[u];
    }
    occ[0] = 0;

    vector<long long> dp(sz, 0);
    for (int i = sz - 1; i >= 0; --i) {
        int u = order[i];
        dp[u] = occ[u];
        for (int c = 0; c < 26; ++c) {
            if (nxt[u][c] != -1) dp[u] += dp[nxt[u][c]];
        }
    }

    string ans;
    int u = 0;
    while (k > 0) {
        for (int c = 0; c < 26; ++c) {
            int v = nxt[u][c];
            if (v == -1) continue;
            if (k <= dp[v]) {
                ans.push_back(char('a' + c));
                if (k <= occ[v]) {
                    k = 0;
                } else {
                    k -= occ[v];
                    u = v;
                }
                break;
            }
            k -= dp[v];
        }
    }

    cout << ans << '\n';
    return 0;
}
