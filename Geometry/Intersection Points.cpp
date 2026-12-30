// Problem: Intersection Points
// Problem Link: https://cses.fi/problemset/task/1740
// Approach: Sweep line over x-coordinates with Fenwick tree over active horizontal y-coordinates
// TC: O(n log C)
// SC: O(n + C)

#include <bits/stdc++.h>
using namespace std;

const int OFFSET = 1000001;
const int MAXY = 2000005;

struct BIT {
    vector<int> bit;
    BIT() : bit(MAXY, 0) {}
    void add(int i, int delta) {
        for (; i < MAXY; i += i & -i) bit[i] += delta;
    }
    int sum(int i) const {
        int res = 0;
        for (; i > 0; i -= i & -i) res += bit[i];
        return res;
    }
    int range(int l, int r) const {
        return sum(r) - sum(l - 1);
    }
};

struct Event {
    int x, type, y1, y2; // type: 0=add H, 1=query V, 2=rem H
    bool operator<(const Event& o) const {
        if (x != o.x) return x < o.x;
        return type < o.type;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Event> events;
    events.reserve(2 * n);

    for (int i = 0; i < n; ++i) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        if (y1 == y2) {
            if (x1 > x2) swap(x1, x2);
            events.push_back({x1, 0, y1 + OFFSET, 0});
            events.push_back({x2, 2, y1 + OFFSET, 0});
        } else {
            if (y1 > y2) swap(y1, y2);
            events.push_back({x1, 1, y1 + OFFSET, y2 + OFFSET});
        }
    }

    sort(events.begin(), events.end());
    BIT bit;
    long long ans = 0;
    for (const auto& e : events) {
        if (e.type == 0) bit.add(e.y1, 1);
        else if (e.type == 2) bit.add(e.y1, -1);
        else ans += bit.range(e.y1, e.y2);
    }

    cout << ans << '\n';
    return 0;
}
