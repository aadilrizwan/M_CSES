// Problem: Cyclic Array
// Problem Link: https://cses.fi/problemset/task/1191
// Approach: Double the array and use two pointers to find the farthest greedy jump from each index with sum <= k. Build a binary lifting table to compute the minimum jumps covering n elements from each starting index.
// TC: O(n log n)
// SC: O(n log n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;
    cin >> n >> k;
    vector<long long> a(2 * n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        a[i + n] = a[i];
    }

    int m = 2 * n;
    int LOG = 1;
    while ((1 << LOG) <= n) LOG++;

    vector<vector<int>> up(LOG, vector<int>(m + 1, m));
    int r = 0;
    long long sum = 0;
    for (int l = 0; l < m; l++) {
        while (r < m && sum + a[r] <= k) {
            sum += a[r];
            r++;
        }
        up[0][l] = r;
        sum -= a[l];
    }
    up[0][m] = m;

    for (int p = 1; p < LOG; p++) {
        for (int i = 0; i <= m; i++) {
            up[p][i] = up[p - 1][up[p - 1][i]];
        }
    }

    int ans = n;
    for (int i = 0; i < n; i++) {
        int cur = i;
        int steps = 0;
        for (int p = LOG - 1; p >= 0; p--) {
            if (up[p][cur] < i + n) {
                cur = up[p][cur];
                steps += (1 << p);
            }
        }
        ans = min(ans, steps + 1);
    }

    cout << ans << '\n';
    return 0;
}
