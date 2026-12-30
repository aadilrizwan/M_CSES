// Problem: Distinct Values Sum
// Problem Link: https://cses.fi/problemset/task/3150
// Approach: Count each element's contribution as its first occurrence in subarrays: (i - last_pos[x_i]) * (n - i + 1).
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    vector<int> vals = a;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    vector<int> last(vals.size(), 0);
    long long ans = 0;
    for (int i = 1; i <= n; i++) {
        int id = (int)(lower_bound(vals.begin(), vals.end(), a[i - 1]) - vals.begin());
        ans += 1LL * (i - last[id]) * (n - i + 1);
        last[id] = i;
    }

    cout << ans << '\n';
    return 0;
}
