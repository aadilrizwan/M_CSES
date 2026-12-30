// Problem: Graph Paths II
// Problem Link: https://cses.fi/problemset/task/1724
// Approach: Min-plus matrix exponentiation of the weighted adjacency matrix
// TC: O(n^3 log k)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

static const long long INF = 4'000'000'000'000'000'000LL;
using Mat = vector<vector<long long>>;

Mat mul(const Mat& a, const Mat& b, int n) {
    Mat c(n, vector<long long>(n, INF));
    for (int i = 0; i < n; ++i) {
        for (int p = 0; p < n; ++p) {
            if (a[i][p] == INF) continue;
            long long aip = a[i][p];
            for (int j = 0; j < n; ++j) {
                if (b[p][j] == INF) continue;
                c[i][j] = min(c[i][j], aip + b[p][j]);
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

    Mat base(n, vector<long long>(n, INF));
    for (int i = 0; i < m; ++i) {
        int a, b;
        long long c;
        cin >> a >> b >> c;
        base[a - 1][b - 1] = min(base[a - 1][b - 1], c);
    }

    Mat res(n, vector<long long>(n, INF));
    for (int i = 0; i < n; ++i) res[i][i] = 0;

    while (k > 0) {
        if (k & 1) res = mul(res, base, n);
        base = mul(base, base, n);
        k >>= 1;
    }

    if (res[0][n - 1] == INF) cout << -1 << '\n';
    else cout << res[0][n - 1] << '\n';
    return 0;
}
