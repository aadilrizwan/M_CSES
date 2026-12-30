// Problem: Course Schedule II
// Problem Link: https://cses.fi/problemset/task/1757
// Approach: Kahn's algorithm on the reversed graph with a max-heap, then reverse result
// TC: O((n + m) log n)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> radj(n + 1);
    vector<int> indeg(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        radj[b].push_back(a);
        indeg[a]++;
    }

    priority_queue<int> pq;
    for (int i = 1; i <= n; i++) {
        if (indeg[i] == 0) pq.push(i);
    }

    vector<int> order;
    order.reserve(n);
    while (!pq.empty()) {
        int u = pq.top();
        pq.pop();
        order.push_back(u);
        for (int v : radj[u]) {
            if (--indeg[v] == 0) pq.push(v);
        }
    }

    reverse(order.begin(), order.end());
    for (int i = 0; i < n; i++) {
        cout << order[i] << (i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
