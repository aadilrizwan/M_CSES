// Problem: Sum of Three Values
// Problem Link: https://cses.fi/problemset/task/1641
// Approach: Sort value-index pairs, fix one element, and run two pointers on the suffix to find the remaining pair.
// TC: O(n^2)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; ll x; cin >> n >> x;
    vector<pair<ll, int>> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i].first;
        a[i].second = i + 1;
    }
    sort(a.begin(), a.end());
    for (int i = 0; i < n; i++) {
        ll target = x - a[i].first;
        int l = i + 1, r = n - 1;
        while (l < r) {
            ll s = a[l].first + a[r].first;
            if (s == target) {
                cout << a[i].second << " " << a[l].second << " " << a[r].second << "\n";
                return 0;
            }
            if (s < target) l++;
            else r--;
        }
    }
    cout << "IMPOSSIBLE\n";
    return 0;
}
