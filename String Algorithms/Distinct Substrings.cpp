// Problem: Distinct Substrings
// Problem Link: https://cses.fi/problemset/task/2105
// Approach: Suffix Automaton summing len[u] - len[link[u]] over all non-root states
// TC: O(n)
// SC: O(n * 26)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = (int)s.size();
    int max_st = 2 * n + 5;

    vector<array<int, 26>> nxt(max_st);
    vector<int> len(max_st, 0), link(max_st, -1);
    nxt[0].fill(-1);
    int sz = 1, last = 0;

    for (char ch : s) {
        int c = ch - 'a';
        int cur = sz++;
        nxt[cur].fill(-1);
        len[cur] = len[last] + 1;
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
                while (p != -1 && nxt[p][c] == q) {
                    nxt[p][c] = clone;
                    p = link[p];
                }
                link[q] = link[cur] = clone;
            }
        }
        last = cur;
    }

    long long ans = 0;
    for (int i = 1; i < sz; ++i) {
        ans += len[i] - len[link[i]];
    }
    cout << ans << '\n';
    return 0;
}
