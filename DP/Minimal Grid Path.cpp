// Problem: Minimal Grid Path
// Problem Link: https://cses.fi/problemset/task/3359
// Approach: Diagonal frontier sweep keeping only reachable cells whose next step achieves the smallest character.
// TC: O(n^2)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    vector<string> g(n);
    for (int i = 0; i < n; i++) cin >> g[i];
    string ans;
    ans.reserve(2 * n - 1);
    ans.push_back(g[0][0]);
    vector<pair<int, int>> cur = {{0, 0}}, nxt;
    vector<int> seen(n, -1);
    for (int step = 1; step <= 2 * n - 2; step++) {
        char best = 'Z' + 1;
        for (auto &[r, c] : cur) {
            if (r + 1 < n) best = min(best, g[r + 1][c]);
            if (c + 1 < n) best = min(best, g[r][c + 1]);
        }
        ans.push_back(best);
        nxt.clear();
        for (auto &[r, c] : cur) {
            if (r + 1 < n && g[r + 1][c] == best && seen[r + 1] != step) {
                seen[r + 1] = step;
                nxt.push_back({r + 1, c});
            }
            if (c + 1 < n && g[r][c + 1] == best && seen[r] != step) {
                seen[r] = step;
                nxt.push_back({r, c + 1});
            }
        }
        cur.swap(nxt);
    }
    cout << ans << "\n";
    return 0;
}
