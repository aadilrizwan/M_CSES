// Problem: Array Description
// Problem Link: https://cses.fi/problemset/task/1746
// Approach: DP where dp[i][v] is the number of valid prefixes ending with value v at index i.
// TC: O(n * m)
// SC: O(m)

#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int mod = 1e9+7;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    vector<int> x(n);
    for (int i = 0; i < n; i++) cin >> x[i];
    vector<int> dp(m + 2, 0), ndp(m + 2, 0);
    if (x[0] == 0) {
        for (int v = 1; v <= m; v++) dp[v] = 1;
    } else {
        dp[x[0]] = 1;
    }
    for (int i = 1; i < n; i++) {
        fill(ndp.begin(), ndp.end(), 0);
        int lo = (x[i] == 0 ? 1 : x[i]);
        int hi = (x[i] == 0 ? m : x[i]);
        for (int v = lo; v <= hi; v++) {
            ll sum = (ll)dp[v - 1] + dp[v] + dp[v + 1];
            ndp[v] = (int)(sum % mod);
        }
        dp.swap(ndp);
    }
    ll ans = 0;
    for (int v = 1; v <= m; v++) ans = (ans + dp[v]) % mod;
    cout << ans << "\n";
    return 0;
}
