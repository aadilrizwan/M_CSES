// Problem: Border Subgrid Count II
// Problem Link: https://cses.fi/problemset/task/3418
// Approach: Fix top and bottom rows while tracking which columns are uniformly equal to the top-row letter across [r1..r2]. In each maximal run of matching top/bottom letters, pick any pair of uniform columns.
// TC: O(n^3)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<string> g(n);
    for (int i = 0; i < n; i++) cin >> g[i];

    vector<long long> ans(k, 0);
    vector<unsigned char> vert(n);

    for (int r1 = 0; r1 < n; r1++) {
        fill(vert.begin(), vert.end(), 1);
        const string& top = g[r1];
        for (int r2 = r1; r2 < n; r2++) {
            const string& bot = g[r2];
            int c = 0;
            while (c < n) {
                char ch = top[c];
                if (bot[c] != ch) {
                    vert[c] = 0;
                    c++;
                    continue;
                }
                int cnt = 0;
                while (c < n && top[c] == ch && bot[c] == ch) {
                    cnt += vert[c];
                    c++;
                }
                ans[ch - 'A'] += 1LL * cnt * (cnt + 1) / 2;
            }
        }
    }

    for (int i = 0; i < k; i++) {
        cout << ans[i] << '\n';
    }
    return 0;
}
