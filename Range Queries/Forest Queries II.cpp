// Problem: Forest Queries II
// Problem Link: https://cses.fi/problemset/task/1739
// Approach: 2D Fenwick tree (BIT) supporting cell toggles and rectangle sum queries.
// TC: O(n^2 + q log^2 n)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1005;
int n, bit[MAXN][MAXN], grid[MAXN][MAXN];

void add(int y, int x, int v) {
    for (int i = y; i <= n; i += i & -i)
        for (int j = x; j <= n; j += j & -j)
            bit[i][j] += v;
}

int sum(int y, int x) {
    int s = 0;
    for (int i = y; i > 0; i -= i & -i)
        for (int j = x; j > 0; j -= j & -j)
            s += bit[i][j];
    return s;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int q; cin >> n >> q;
    for (int i = 1; i <= n; i++) {
        string s; cin >> s;
        for (int j = 1; j <= n; j++) {
            grid[i][j] = (s[j - 1] == '*');
            bit[i][j] += grid[i][j];
        }
    }
    // O(n^2) 2D BIT build
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int pj = j + (j & -j);
            if (pj <= n) bit[i][pj] += bit[i][j];
        }
    }
    for (int i = 1; i <= n; i++) {
        int pi = i + (i & -i);
        if (pi <= n) {
            for (int j = 1; j <= n; j++) bit[pi][j] += bit[i][j];
        }
    }

    while (q--) {
        int type; cin >> type;
        if (type == 1) {
            int y, x; cin >> y >> x;
            int delta = grid[y][x] ? -1 : 1;
            grid[y][x] ^= 1;
            add(y, x, delta);
        } else {
            int y1, x1, y2, x2; cin >> y1 >> x1 >> y2 >> x2;
            int ans = sum(y2, x2) - sum(y1 - 1, x2) - sum(y2, x1 - 1) + sum(y1 - 1, x1 - 1);
            cout << ans << '\n';
        }
    }
    return 0;
}
