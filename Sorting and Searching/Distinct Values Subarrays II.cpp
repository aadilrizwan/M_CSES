// Problem: Distinct Values Subarrays II
// Problem Link: https://cses.fi/problemset/task/2428
// Approach: Two-pointer sliding window maintaining frequency of elements and count of distinct values <= k.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, k; cin >> n >> k;
    vector<int> x(n);
    for (int i = 0; i < n; i++) cin >> x[i];
    map<int, int> freq;
    int distinct = 0, l = 0;
    ll ans = 0;
    for (int r = 0; r < n; r++) {
        if (freq[x[r]]++ == 0) distinct++;
        while (distinct > k) {
            if (--freq[x[l]] == 0) distinct--;
            l++;
        }
        ans += r - l + 1;
    }
    cout << ans << "\n";
    return 0;
}
