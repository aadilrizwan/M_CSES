// Problem: Monster Game I
// Problem Link: https://cses.fi/problemset/task/2084
// Approach: Monotone deque Convex Hull Trick since skill factors f_i are non-increasing and strengths s_i are non-decreasing.
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct Line {
    long long m, b;
    long long eval(long long x) const { return m * x + b; }
};

// Returns true if line l2 is never strictly better than l1 and l3 (with l1.m > l2.m > l3.m)
inline bool bad(const Line& l1, const Line& l2, const Line& l3) {
    return (__int128)(l2.b - l1.b) * (l2.m - l3.m) >= (__int128)(l3.b - l2.b) * (l1.m - l2.m);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long x;
    cin >> n >> x;
    vector<long long> s(n + 1), f(n + 1);
    for (int i = 1; i <= n; i++) cin >> s[i];
    for (int i = 1; i <= n; i++) cin >> f[i];
    f[0] = x;

    vector<Line> dq;
    dq.reserve(n + 1);
    int head = 0;

    auto add_line = [&](long long m, long long b) {
        if ((int)dq.size() > head && dq.back().m == m) {
            if (b >= dq.back().b) return;
            dq.pop_back();
        }
        Line nl{m, b};
        while ((int)dq.size() - head >= 2 && bad(dq[dq.size() - 2], dq.back(), nl)) {
            dq.pop_back();
        }
        dq.push_back(nl);
    };

    auto query = [&](long long qx) {
        while ((int)dq.size() - head >= 2 && dq[head].eval(qx) >= dq[head + 1].eval(qx)) {
            head++;
        }
        return dq[head].eval(qx);
    };

    add_line(f[0], 0);
    long long ans = 0;
    for (int i = 1; i <= n; i++) {
        long long dp = query(s[i]);
        if (i == n) ans = dp;
        add_line(f[i], dp);
    }

    cout << ans << '\n';
    return 0;
}
