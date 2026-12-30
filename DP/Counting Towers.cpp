// Problem: Counting Towers
// Problem Link: https://cses.fi/problemset/task/2413
// Approach: Precompute DP states up to 1e6: sep[i] = top row split into two 1-wide blocks, joi[i] = top row merged into one 2-wide block.
// TC: O(maxN + t)
// SC: O(maxN)

#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int mod = 1e9+7;
const int MAXN = 1e6 + 5;

int sep[MAXN], joi[MAXN];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    sep[1] = 1;
    joi[1] = 1;
    for (int i = 2; i < MAXN; i++) {
        sep[i] = (int)((4LL * sep[i - 1] + joi[i - 1]) % mod);
        joi[i] = (int)((2LL * joi[i - 1] + sep[i - 1]) % mod);
    }
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        cout << (sep[n] + joi[n]) % mod << "\n";
    }
    return 0;
}
