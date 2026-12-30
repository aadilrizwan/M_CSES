// Problem: Bubble Sort Rounds I
// Problem Link: https://cses.fi/problemset/task/3151
// Approach: Bubble sort is stable and moves each element left by at most 1 per round. With stable sorted target indices dest[i], the answer is max(0, max_i(i - dest[i])).
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<int, int>> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i].first;
        a[i].second = i;
    }
    sort(a.begin(), a.end());

    int ans = 0;
    for (int dest = 0; dest < n; dest++) {
        ans = max(ans, a[dest].second - dest);
    }

    cout << ans << '\n';
    return 0;
}
