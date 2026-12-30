// Problem: Distinct Values Subarrays
// Problem Link: https://cses.fi/problemset/task/3420
// Approach: Sliding window tracking the last seen index of each value; at right index r, valid starts are [l..r].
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
    map<int, int> last;
    int l = 0;
    ll ans = 0;
    for (int r = 0; r < n; r++) {
        int x; cin >> x;
        auto it = last.find(x);
        if (it != last.end() && it->second >= l) l = it->second + 1;
        last[x] = r;
        ans += r - l + 1;
    }
    cout << ans << "\n";
    return 0;
}
