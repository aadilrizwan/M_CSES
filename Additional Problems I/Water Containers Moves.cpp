// Problem: Water Containers Moves
// Problem Link: https://cses.fi/problemset/task/3213
// Approach: Every reachable state lies on the boundary of [0, a] x [0, b] (at most 2(a + b) states). Run Dijkstra weighted by the amount of water moved per operation to reach any state (x, j), then reconstruct the move sequence.
// TC: O((a + b) log(a + b))
// SC: O(a + b)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int a, b, x;
    cin >> a >> b >> x;

    if (x > a) {
        cout << -1 << '\n';
        return 0;
    }

    const int max_states = 2 * (b + 1) + 2 * (a + 1);
    auto enc = [&](int i, int j) {
        if (i == 0) return j;
        if (i == a) return (b + 1) + j;
        if (j == 0) return 2 * (b + 1) + i;
        return 2 * (b + 1) + (a + 1) + i;
    };

    const string move_names[6] = {
        "FILL A", "FILL B", "EMPTY A", "EMPTY B", "MOVE A B", "MOVE B A"
    };

    const long long INF = 4e18;
    vector<long long> dist(max_states, INF);
    vector<int> parent(max_states, -1);
    vector<int> pmove(max_states, -1);

    struct Node {
        long long d;
        int i, j;
        bool operator>(const Node& o) const { return d > o.d; }
    };

    priority_queue<Node, vector<Node>, greater<Node>> pq;
    int s = enc(0, 0);
    dist[s] = 0;
    pq.push({0, 0, 0});

    int goal = -1;
    while (!pq.empty()) {
        auto [d, i, j] = pq.top();
        pq.pop();
        int u = enc(i, j);
        if (d != dist[u]) continue;
        if (i == x) {
            goal = u;
            break;
        }

        auto try_move = [&](int ni, int nj, int cost, int mid) {
            if (cost == 0) return;
            int v = enc(ni, nj);
            if (d + cost < dist[v]) {
                dist[v] = d + cost;
                parent[v] = u;
                pmove[v] = mid;
                pq.push({dist[v], ni, nj});
            }
        };

        try_move(a, j, a - i, 0);                 // FILL A
        try_move(i, b, b - j, 1);                 // FILL B
        try_move(0, j, i, 2);                     // EMPTY A
        try_move(i, 0, j, 3);                     // EMPTY B
        int pour_ab = min(i, b - j);
        try_move(i - pour_ab, j + pour_ab, pour_ab, 4); // MOVE A B
        int pour_ba = min(j, a - i);
        try_move(i + pour_ba, j - pour_ba, pour_ba, 5); // MOVE B A
    }

    if (goal == -1) {
        cout << -1 << '\n';
        return 0;
    }

    vector<int> path;
    for (int cur = goal; cur != s; cur = parent[cur]) {
        path.push_back(pmove[cur]);
    }
    reverse(path.begin(), path.end());

    cout << path.size() << ' ' << dist[goal] << '\n';
    for (int mid : path) {
        cout << move_names[mid] << '\n';
    }
    return 0;
}
