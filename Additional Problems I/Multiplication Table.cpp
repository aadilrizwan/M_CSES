// Problem: Multiplication Table
// Problem Link: https://cses.fi/problemset/task/2422
// Approach: Binary search the median value mid in [1, n^2], counting entries <= mid as sum_{i=1}^n min(n, mid / i).
// TC: O(n log n)
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    cin >> n;

    long long need = (n * n + 1) / 2;
    long long lo = 1, hi = n * n;
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        long long cnt = 0;
        for (long long i = 1; i <= n; i++) {
            cnt += min(n, mid / i);
        }
        if (cnt >= need) hi = mid;
        else lo = mid + 1;
    }

    cout << lo << '\n';
    return 0;
}
