// Problem: Writing Numbers
// Problem Link: https://cses.fi/problemset/task/1086
// Approach: Digit 1 is always used at least as frequently as any other digit in 1..X. Binary search the largest X whose count of digit 1s in 1..X is <= n.
// TC: O((log n)^2)
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;

static unsigned long long count_ones(unsigned long long x) {
    unsigned long long cnt = 0;
    for (unsigned long long p = 1; p <= x; ) {
        unsigned long long q = x / p;
        unsigned long long higher = q / 10;
        unsigned long long cur = q % 10;
        unsigned long long lower = x % p;
        if (cur == 0) cnt += higher * p;
        else if (cur == 1) cnt += higher * p + lower + 1;
        else cnt += (higher + 1) * p;
        if (p > x / 10) break;
        p *= 10;
    }
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unsigned long long n;
    cin >> n;

    unsigned long long lo = 1, hi = 1'000'000'000'000'000'000ULL;
    while (lo < hi) {
        unsigned long long mid = lo + (hi - lo + 1) / 2;
        if (count_ones(mid) <= n) lo = mid;
        else hi = mid - 1;
    }

    cout << lo << '\n';
    return 0;
}
