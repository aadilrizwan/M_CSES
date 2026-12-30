// Problem: K-th Highest Score
// Problem Link: https://cses.fi/problemset/task/3305
// Approach: Binary search partition count taken from Finland with memoized queries (<= 100).
// TC: O(log n)
// SC: O(log n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    if (!(cin >> n >> k)) return 0;

    const int INF = 2000000000;
    unordered_map<int, int> cacheF, cacheS;

    auto getF = [&](int i) -> int {
        if (i <= 0) return INF;
        if (i > n) return 0;
        auto it = cacheF.find(i);
        if (it != cacheF.end()) return it->second;
        cout << "F " << i << endl;
        int val;
        if (!(cin >> val)) exit(0);
        return cacheF[i] = val;
    };

    auto getS = [&](int i) -> int {
        if (i <= 0) return INF;
        if (i > n) return 0;
        auto it = cacheS.find(i);
        if (it != cacheS.end()) return it->second;
        cout << "S " << i << endl;
        int val;
        if (!(cin >> val)) exit(0);
        return cacheS[i] = val;
    };

    int lo = max(0, k - n);
    int hi = min(k, n);
    while (lo <= hi) {
        int x = (lo + hi) >> 1;
        int y = k - x;
        int fx = getF(x);
        int sy1 = getS(y + 1);
        if (fx < sy1) {
            hi = x - 1;
            continue;
        }
        int sy = getS(y);
        int fx1 = getF(x + 1);
        if (sy < fx1) {
            lo = x + 1;
            continue;
        }
        cout << "! " << min(fx, sy) << endl;
        return 0;
    }

    return 0;
}
