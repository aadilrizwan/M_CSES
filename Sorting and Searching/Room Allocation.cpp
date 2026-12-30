// Problem: Room Allocation
// Problem Link: https://cses.fi/problemset/task/1164
// Approach: Sort customers by arrival; use a min-heap of (departure, room_id) to reuse the earliest freed room.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct Cust {
    int a, b, id;
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    vector<Cust> c(n);
    for (int i = 0; i < n; i++) {
        cin >> c[i].a >> c[i].b;
        c[i].id = i;
    }
    sort(c.begin(), c.end(), [](const Cust &x, const Cust &y) {
        return x.a < y.a;
    });
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    vector<int> ans(n);
    int rooms = 0;
    for (auto &u : c) {
        if (!pq.empty() && pq.top().first < u.a) {
            int r = pq.top().second;
            pq.pop();
            ans[u.id] = r;
            pq.push({u.b, r});
        } else {
            rooms++;
            ans[u.id] = rooms;
            pq.push({u.b, rooms});
        }
    }
    cout << rooms << "\n";
    for (int i = 0; i < n; i++) cout << ans[i] << (i + 1 == n ? '\n' : ' ');
    return 0;
}
