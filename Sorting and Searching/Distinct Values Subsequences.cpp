// Problem: Distinct Values Subsequences
// Problem Link: https://cses.fi/problemset/task/3421
// Approach: For each distinct value appearing c times, we have (c+1) choices (pick one occurrence or skip); subtract the empty subsequence.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int mod = 1e9+7;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    map<int, int> cnt;
    for (int i = 0; i < n; i++) {
        int x; cin >> x;
        cnt[x]++;
    }
    ll ans = 1;
    for (auto &[v, c] : cnt) {
        ans = ans * (c + 1) % mod;
    }
    cout << (ans - 1 + mod) % mod << "\n";
    return 0;
}
