// Problem: Sum of Two Values
// Problem Link: https://cses.fi/problemset/task/1640
// Approach: Store value->index in a map (or sorted pairs with two pointers); sorted two pointers avoids hash collisions.
// TC: O(n log n)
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
    int l = 0, r = n - 1;
    while (l < r) {
        ll s = a[l].first + a[r].first;
        if (s == x) {
            cout << a[l].second << " " << a[r].second << "\n";
            return 0;
        }
        if (s < x) l++;
        else r--;
    }
    cout << "IMPOSSIBLE\n";
    return 0;
}
