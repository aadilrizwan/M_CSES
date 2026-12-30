// Problem: Movie Festival II
// Problem Link: https://cses.fi/problemset/task/1632
// Approach: Sort movies by end time; assign each movie to the member who finishes latest yet <= start time (multiset).
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, k; cin >> n >> k;
    vector<pair<int, int>> movies(n);
    for (int i = 0; i < n; i++) cin >> movies[i].second >> movies[i].first; // (end, start)
    sort(movies.begin(), movies.end());
    multiset<int> ends;
    for (int i = 0; i < k; i++) ends.insert(0);
    int ans = 0;
    for (auto &[e, s] : movies) {
        auto it = ends.upper_bound(s);
        if (it == ends.begin()) continue;
        ends.erase(prev(it));
        ends.insert(e);
        ans++;
    }
    cout << ans << "\n";
    return 0;
}
