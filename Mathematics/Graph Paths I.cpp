// Problem: Graph Paths I
// Problem Link: https://cses.fi/problemset/task/1723
// Approach: Matrix exponentiation of the adjacency matrix modulo 1e9+7
// TC: O(n^3 log k)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1'000'000'007;
using Mat = vector<vector<long long>>;

Mat mul(const Mat& a, const Mat& b, int n) {
    Mat c(n, vector<long long>(n, 0));
    for (int i = 0; i < n; ++i) {
        for (int p = 0; p < n; ++p) {
            if (a[i][p] == 0) continue;
            long long aik = a[i][p];
            for (int j = 0; j < n; ++j) {
                c[i][j] = (c[i][j] + aik * b[p][j]) % MOD;
            }
        }
    }
    return c;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    long long k;
    cin >> n >> m >> k;

    Mat base(n, vector<long long>(n, 0));
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        ++base[a - 1][b - 1];
    }

    Mat res(n, vector<long long>(n, 0));
    for (int i = 0; i < n; ++i) res[i][i] = 1;

    while (k > 0) {
        if (k & 1) res = mul(res, base, n);
        base = mul(base, base, n);
        k >>= 1;
    }

    cout << res[0][n - 1] << '\n';
    return 0;
}
