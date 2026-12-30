// Problem: System of Linear Equations
// Problem Link: https://cses.fi/problemset/task/3154
// Approach: Gaussian elimination to row echelon form modulo 1e9+7 followed by back-substitution
// TC: O(n * m * min(n, m))
// SC: O(n * m)

#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1'000'000'007;

long long modpow(long long base, long long exp) {
    long long res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) res = res * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<long long>> a(n, vector<long long>(m + 1));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j <= m; ++j) {
            cin >> a[i][j];
            a[i][j] %= MOD;
        }
    }

    vector<int> where(m, -1);
    int row = 0;
    for (int col = 0; col < m && row < n; ++col) {
        int sel = row;
        while (sel < n && a[sel][col] == 0) ++sel;
        if (sel == n) continue;

        swap(a[sel], a[row]);
        where[col] = row;

        long long inv = modpow(a[row][col], MOD - 2);
        for (int j = col; j <= m; ++j) {
            a[row][j] = a[row][j] * inv % MOD;
        }

        for (int i = row + 1; i < n; ++i) {
            long long factor = a[i][col];
            if (factor == 0) continue;
            a[i][col] = 0;
            for (int j = col + 1; j <= m; ++j) {
                a[i][j] = (a[i][j] - factor * a[row][j]) % MOD;
                if (a[i][j] < 0) a[i][j] += MOD;
            }
        }
        ++row;
    }

    for (int i = row; i < n; ++i) {
        if (a[i][m] != 0) {
            cout << -1 << '\n';
            return 0;
        }
    }

    vector<long long> x(m, 0);
    for (int col = m - 1; col >= 0; --col) {
        if (where[col] == -1) continue;
        int r = where[col];
        long long val = a[r][m];
        for (int j = col + 1; j < m; ++j) {
            val = (val - a[r][j] * x[j]) % MOD;
        }
        if (val < 0) val += MOD;
        x[col] = val;
    }

    for (int i = 0; i < m; ++i) {
        cout << x[i] << (i + 1 == m ? '\n' : ' ');
    }
    return 0;
}
