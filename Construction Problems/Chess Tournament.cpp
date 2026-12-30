// Problem: Chess Tournament
// Problem Link: https://cses.fi/problemset/task/1697
// Approach: Havel-Hakimi greedy algorithm using a max-heap to connect the highest-degree player to the next d highest-degree players.
// TC: O((n + sum x) log n)
// SC: O(n + sum x)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    priority_queue<pair<int, int>> pq;
    long long sum = 0;
    for (int i = 1; i <= n; i++) {
        int x; cin >> x;
        sum += x;
        if (x > 0) pq.push({x, i});
    }
    if (sum % 2 != 0) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    vector<pair<int, int>> games;
    games.reserve(sum / 2);
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > (int)pq.size()) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
        vector<pair<int, int>> tmp;
        tmp.reserve(d);
        for (int i = 0; i < d; i++) {
            auto [dv, v] = pq.top(); pq.pop();
            games.push_back({u, v});
            if (dv > 1) tmp.push_back({dv - 1, v});
        }
        for (auto &item : tmp) pq.push(item);
    }
    cout << games.size() << "\n";
    for (auto &[u, v] : games) cout << u << " " << v << "\n";
    return 0;
}
