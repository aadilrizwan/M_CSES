// Problem: Flight Routes
// Problem Link: https://cses.fi/problemset/task/1196
// Approach: Modified Dijkstra keeping a count of popped paths per node; stop pushing once a node has been finalized k times.
// TC: O(k * (n + m) log(k * n))
// SC: O(n + m + k * n)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m, k; cin >> n >> m >> k;
    vector<vector<pair<int, ll>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b; ll c; cin >> a >> b >> c;
        adj[a].push_back({b, c});
    }
    vector<int> cnt(n + 1, 0);
    vector<ll> ans;
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    pq.push({0, 1});
    while (!pq.empty() && (int)ans.size() < k) {
        auto [d, u] = pq.top(); pq.pop();
        if (cnt[u] >= k) continue;
        cnt[u]++;
        if (u == n) ans.push_back(d);
        for (auto &[v, w] : adj[u]) {
            if (cnt[v] < k) pq.push({d + w, v});
        }
    }
    for (int i = 0; i < k; i++) cout << ans[i] << (i + 1 == k ? '\n' : ' ');
    return 0;
}
