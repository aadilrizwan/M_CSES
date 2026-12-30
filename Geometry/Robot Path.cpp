// Problem: Robot Path
// Problem Link: https://cses.fi/problemset/task/1742
// Approach: Merge consecutive collinear moves, truncate at first reversal, binary search with sweep-line intersection check
// TC: O(n log^2 n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct Seg {
    int id;
    long long x1, y1, x2, y2; // start -> end
    bool horiz;
};

int dir_idx(char c) {
    if (c == 'U') return 0;
    if (c == 'R') return 1;
    if (c == 'D') return 2;
    return 3;
}

bool has_intersection(const vector<Seg>& segs, int k) {
    vector<array<long long, 3>> hs, vs; // (fixed, lo, hi)
    hs.reserve(k);
    vs.reserve(k);

    struct Event {
        long long x;
        int type; // 0=add H, 1=query V, 2=rem H
        long long y1, y2;
        int id;
        bool operator<(const Event& o) const {
            if (x != o.x) return x < o.x;
            return type < o.type;
        }
    };
    vector<Event> events;
    events.reserve(2 * k);

    for (int i = 0; i < k; ++i) {
        const auto& s = segs[i];
        if (s.horiz) {
            long long lx = min(s.x1, s.x2), rx = max(s.x1, s.x2);
            hs.push_back({s.y1, lx, rx});
            events.push_back({lx, 0, s.y1, s.y1, s.id});
            events.push_back({rx, 2, s.y1, s.y1, s.id});
        } else {
            long long ly = min(s.y1, s.y2), ry = max(s.y1, s.y2);
            vs.push_back({s.x1, ly, ry});
            events.push_back({s.x1, 1, ly, ry, s.id});
        }
    }

    sort(hs.begin(), hs.end());
    for (size_t i = 1; i < hs.size(); ++i) {
        if (hs[i][0] == hs[i - 1][0] && hs[i][1] <= hs[i - 1][2]) return true;
    }
    sort(vs.begin(), vs.end());
    for (size_t i = 1; i < vs.size(); ++i) {
        if (vs[i][0] == vs[i - 1][0] && vs[i][1] <= vs[i - 1][2]) return true;
    }

    sort(events.begin(), events.end());
    map<long long, int> active;
    for (const auto& e : events) {
        if (e.type == 0) {
            active[e.y1] = e.id;
        } else if (e.type == 2) {
            active.erase(e.y1);
        } else {
            auto it = active.lower_bound(e.y1);
            while (it != active.end() && it->first <= e.y2) {
                if (abs(it->second - e.id) >= 2) return true;
                ++it;
            }
        }
    }
    return false;
}

long long hit_dist(const Seg& last, const Seg& prev) {
    const long long INF = 4e18;
    if (last.horiz) {
        long long lx = min(last.x1, last.x2), rx = max(last.x1, last.x2);
        if (prev.horiz) {
            if (prev.y1 != last.y1) return INF;
            long long pl = min(prev.x1, prev.x2), pr = max(prev.x1, prev.x2);
            long long L = max(lx, pl), R = min(rx, pr);
            if (L > R) return INF;
            return last.x2 > last.x1 ? (L - last.x1) : (last.x1 - R);
        } else {
            long long py1 = min(prev.y1, prev.y2), py2 = max(prev.y1, prev.y2);
            if (lx <= prev.x1 && prev.x1 <= rx && py1 <= last.y1 && last.y1 <= py2) {
                return llabs(prev.x1 - last.x1);
            }
            return INF;
        }
    } else {
        long long ly = min(last.y1, last.y2), ry = max(last.y1, last.y2);
        if (!prev.horiz) {
            if (prev.x1 != last.x1) return INF;
            long long pl = min(prev.y1, prev.y2), pr = max(prev.y1, prev.y2);
            long long L = max(ly, pl), R = min(ry, pr);
            if (L > R) return INF;
            return last.y2 > last.y1 ? (L - last.y1) : (last.y1 - R);
        } else {
            long long px1 = min(prev.x1, prev.x2), px2 = max(prev.x1, prev.x2);
            if (ly <= prev.y1 && prev.y1 <= ry && px1 <= last.x1 && last.x1 <= px2) {
                return llabs(prev.y1 - last.y1);
            }
            return INF;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<int, long long>> cmds;
    cmds.reserve(n);

    for (int i = 0; i < n; ++i) {
        char c;
        long long d;
        cin >> c >> d;
        int di = dir_idx(c);
        if (!cmds.empty() && cmds.back().first == di) {
            cmds.back().second += d;
        } else if (!cmds.empty() && (cmds.back().first ^ 2) == di) {
            break;
        } else {
            cmds.emplace_back(di, d);
        }
    }

    const long long dx[4] = {0, 1, 0, -1};
    const long long dy[4] = {1, 0, -1, 0};

    int m = (int)cmds.size();
    vector<Seg> segs(m);
    vector<long long> pref(m + 1, 0);
    long long cx = 0, cy = 0;
    for (int i = 0; i < m; ++i) {
        auto [di, d] = cmds[i];
        long long nx = cx + dx[di] * d;
        long long ny = cy + dy[di] * d;
        segs[i] = {i, cx, cy, nx, ny, di == 1 || di == 3};
        pref[i + 1] = pref[i] + d;
        cx = nx;
        cy = ny;
    }

    if (!has_intersection(segs, m)) {
        cout << pref[m] << '\n';
        return 0;
    }

    int lo = 3, hi = m;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        if (has_intersection(segs, mid)) hi = mid;
        else lo = mid + 1;
    }

    int k = lo;
    long long best = 4e18;
    for (int j = 0; j <= k - 3; ++j) {
        best = min(best, hit_dist(segs[k - 1], segs[j]));
    }
    cout << pref[k - 1] + best << '\n';
    return 0;
}
