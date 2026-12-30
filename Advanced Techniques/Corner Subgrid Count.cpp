// Problem: Corner Subgrid Count
// Problem Link: https://cses.fi/problemset/task/2137
// Approach: Pack each row into a 64-bit word array; for every pair of rows count shared 1-bits c and add C(c, 2).
// TC: O(n^3 / 64)
// SC: O(n^2 / 64)

#include <bits/stdc++.h>
using namespace std;

static constexpr int MAXN = 3000;
static constexpr int MAXW = (MAXN + 63) / 64;
static uint64_t rows[MAXN][MAXW];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    int W = (n + 63) / 64;

    string s;
    vector<int> active;
    active.reserve(n);
    for (int i = 0; i < n; i++) {
        cin >> s;
        int cnt = 0;
        for (int j = 0; j < n; j++) {
            if (s[j] == '1') {
                rows[i][j >> 6] |= 1ULL << (j & 63);
                cnt++;
            }
        }
        if (cnt >= 2) active.push_back(i);
    }

    long long ans = 0;
    int m = (int)active.size();
    for (int ii = 0; ii < m; ii++) {
        const uint64_t* a = rows[active[ii]];
        for (int jj = ii + 1; jj < m; jj++) {
            const uint64_t* b = rows[active[jj]];
            int c = 0;
            for (int w = 0; w < W; w++) {
                c += __builtin_popcountll(a[w] & b[w]);
            }
            ans += 1LL * c * (c - 1) / 2;
        }
    }

    cout << ans << '\n';
    return 0;
}
