// Problem: Filling Trominos
// Problem Link: https://cses.fi/problemset/task/2423
// Approach: Tileable iff 3|nm, n>=2, m>=2, and not (3 x odd). Decompose using 2x3, 3x2, and one 5x9 base tiling, then greedily color adjacent trominos.
// TC: O(n * m) per test case
// SC: O(n * m)

#include <bits/stdc++.h>
using namespace std;

const int BASE59[5][9] = {
    { 0, 0, 1, 1, 2, 2, 3, 3, 4},
    { 0, 5, 1, 6, 2, 7, 3, 4, 4},
    { 5, 5, 8, 6, 6, 7, 7, 9, 9},
    {10, 8, 8,11,12,12,13, 9,14},
    {10,10,11,11,12,13,13,14,14},
};

void solve() {
    int n, m; cin >> n >> m;
    if ((n * m) % 3 != 0 || n < 2 || m < 2 || (n == 3 && m % 2 == 1) || (m == 3 && n % 2 == 1)) {
        cout << "NO\n";
        return;
    }
    bool swapped = false;
    if (m % 3 != 0) {
        swap(n, m);
        swapped = true;
    }
    // Now m is divisible by 3
    vector<vector<int>> id(n, vector<int>(m, -1));
    int nxt = 0;
    auto put23 = [&](int r, int c) {
        int a = nxt++, b = nxt++;
        id[r][c] = id[r][c + 1] = id[r + 1][c] = a;
        id[r][c + 2] = id[r + 1][c + 1] = id[r + 1][c + 2] = b;
    };
    auto put32 = [&](int r, int c) {
        int a = nxt++, b = nxt++;
        id[r][c] = id[r][c + 1] = id[r + 1][c] = a;
        id[r + 1][c + 1] = id[r + 2][c] = id[r + 2][c + 1] = b;
    };
    if (n % 2 == 0) {
        for (int r = 0; r < n; r += 2)
            for (int c = 0; c < m; c += 3) put23(r, c);
    } else if (m % 2 == 0) {
        for (int c = 0; c < m; c += 2) put32(0, c);
        for (int r = 3; r < n; r += 2)
            for (int c = 0; c < m; c += 3) put23(r, c);
    } else {
        // n >= 5 odd, m >= 9 odd with 3 | m
        int base = nxt;
        nxt += 15;
        for (int r = 0; r < 5; r++)
            for (int c = 0; c < 9; c++) id[r][c] = base + BASE59[r][c];
        for (int c = 9; c < m; c += 3) put23(0, c);
        for (int c = 9; c < m; c += 2) put32(2, c);
        for (int r = 5; r < n; r += 2)
            for (int c = 0; c < m; c += 3) put23(r, c);
    }
    // Greedy coloring with 'A'..'Z' so no two adjacent distinct trominos share a letter
    vector<vector<int>> cells(nxt);
    for (int r = 0; r < n; r++)
        for (int c = 0; c < m; c++) cells[id[r][c]].push_back(r * m + c);
    vector<int> col(nxt, -1);
    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    for (int t = 0; t < nxt; t++) {
        int mask = 0;
        for (int cell : cells[t]) {
            int r = cell / m, c = cell % m;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < n && nc >= 0 && nc < m) {
                    int ot = id[nr][nc];
                    if (ot != t && col[ot] != -1) mask |= (1 << col[ot]);
                }
            }
        }
        int chosen = 0;
        while (mask & (1 << chosen)) chosen++;
        col[t] = chosen;
    }
    cout << "YES\n";
    if (!swapped) {
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < m; c++) cout << (char)('A' + col[id[r][c]]);
            cout << "\n";
        }
    } else {
        for (int c = 0; c < m; c++) {
            for (int r = 0; r < n; r++) cout << (char)('A' + col[id[r][c]]);
            cout << "\n";
        }
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int t; cin >> t;
    while (t--) solve();
    return 0;
}
