// Problem: Missing Coin Sum
// Problem Link: https://cses.fi/problemset/task/2183
// Approach: Sort coins; maintain smallest unformable sum `reach`. If next coin > reach, we have a gap.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    vector<ll> x(n);
    for (int i = 0; i < n; i++) cin >> x[i];
    sort(x.begin(), x.end());
    ll reach = 1; // all sums in [1, reach-1] can be formed
    for (ll c : x) {
        if (c > reach) break;
        reach += c;
    }
    cout << reach << "\n";
    return 0;
}
