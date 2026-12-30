// Problem: Josephus Problem II
// Problem Link: https://cses.fi/problemset/task/2163
// Approach: Fenwick tree (BIT) over remaining positions with binary lifting to find the idx-th alive child in O(log n).
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; long long k; cin >> n >> k;
    vector<int> bit(n + 1, 0);
    auto add = [&](int i, int d) {
        for (; i <= n; i += i & -i) bit[i] += d;
    };
    // Find smallest index with prefix sum >= target (1-indexed)
    int maxPow = 1;
    while (maxPow * 2 <= n) maxPow *= 2;
    auto kth = [&](int target) {
        int idx = 0;
        for (int p = maxPow; p > 0; p >>= 1) {
            if (idx + p <= n && bit[idx + p] < target) {
                target -= bit[idx + p];
                idx += p;
            }
        }
        return idx + 1;
    };
    for (int i = 1; i <= n; i++) add(i, 1);
    long long pos = 0;
    for (int rem = n; rem >= 1; rem--) {
        pos = (pos + k) % rem;
        int who = kth((int)pos + 1);
        cout << who << (rem == 1 ? '\n' : ' ');
        add(who, -1);
    }
    return 0;
}
