// Problem: Swap Round Sorting
// Problem Link: https://cses.fi/problemset/task/1698
// Approach: Decompose the permutation into cycles; any cycle of length >= 2 can be sorted in at most 2 parallel swap rounds by reversing indices.
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> p(n + 1);
    for (int i = 1; i <= n; i++) cin >> p[i];

    vector<int> vis(n + 1, 0);
    vector<pair<int, int>> r1, r2;
    for (int i = 1; i <= n; i++) {
        if (vis[i] || p[i] == i) continue;
        vector<int> cyc;
        int cur = i;
        while (!vis[cur]) {
            vis[cur] = 1;
            cyc.push_back(cur);
            cur = p[cur];
        }
        int L = (int)cyc.size();
        for (int j = 0; j < L - 1 - j; j++) {
            r1.push_back({cyc[j], cyc[L - 1 - j]});
        }
        for (int j = 1; j < L - j; j++) {
            r2.push_back({cyc[j], cyc[L - j]});
        }
    }

    int rounds = !r1.empty() + !r2.empty();
    cout << rounds << '\n';
    if (!r1.empty()) {
        cout << r1.size() << '\n';
        for (auto [a, b] : r1) cout << a << ' ' << b << '\n';
    }
    if (!r2.empty()) {
        cout << r2.size() << '\n';
        for (auto [a, b] : r2) cout << a << ' ' << b << '\n';
    }
    return 0;
}
