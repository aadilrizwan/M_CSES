// Problem: Repeating Substring
// Problem Link: https://cses.fi/problemset/task/2106
// Approach: Suffix Automaton tracking endpos counts and first end positions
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
    vector<int> len(max_st, 0), link(max_st, -1), occ(max_st, 0), first_pos(max_st, 0);
    nxt[0].fill(-1);
    int sz = 1, last = 0;

    for (int i = 0; i < n; ++i) {
        int c = s[i] - 'a';
        int cur = sz++;
        nxt[cur].fill(-1);
        len[cur] = len[last] + 1;
        occ[cur] = 1;
        first_pos[cur] = i;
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
                first_pos[clone] = first_pos[q];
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

    int best_len = 0, best_end = 0;
    for (int i = 1; i < sz; ++i) {
        if (occ[i] >= 2 && len[i] > best_len) {
            best_len = len[i];
            best_end = first_pos[i];
        }
    }

    if (best_len == 0) cout << -1 << '\n';
    else cout << s.substr(best_end - best_len + 1, best_len) << '\n';
    return 0;
}
