// Problem: Permutation Prime Sums
// Problem Link: https://cses.fi/problemset/task/3423
// Approach: By Bertrand's postulate, for each r >= 1 there is a prime p in [r+1, 2r]. Reverse [p-r, r] in permutation b so pairs sum to p, then continue at p-r-1.
// TC: O(n log log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    int lim = 2 * n + 5;
    vector<bool> isPrime(lim, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; 1LL * i * i < lim; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j < lim; j += i) isPrime[j] = false;
        }
    }
    vector<int> b(n + 1);
    int r = n;
    while (r > 0) {
        int p = r + 1;
        while (!isPrime[p]) p++;
        int l = p - r;
        for (int i = l; i <= r; i++) b[i] = p - i;
        r = l - 1;
    }
    for (int i = 1; i <= n; i++) cout << i << (i == n ? '\n' : ' ');
    for (int i = 1; i <= n; i++) cout << b[i] << (i == n ? '\n' : ' ');
    return 0;
}
