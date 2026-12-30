// Problem: Missing Coin Sum Queries
// Problem Link: https://cses.fi/problemset/task/2184
// Approach: Group coins into 30 power-of-two buckets [2^b, 2^(b+1)). Each bucket stores sorted positions, prefix sums, and a sparse table of minimums; greedily extend reachable prefix sum cur.
// TC: O((n + q log n) log V) where V = 10^9
// SC: O(n log n)

#include <bits/stdc++.h>
using namespace std;

const int MAXB = 30;

struct Bucket {
    vector<int> pos;
    vector<long long> pref;
    vector<vector<int>> st;

    void build(const vector<int>& vals) {
        int m = (int)pos.size();
        if (m == 0) return;
        pref.assign(m + 1, 0);
        for (int i = 0; i < m; i++) pref[i + 1] = pref[i] + vals[i];
        int lg = 32 - __builtin_clz(m);
        st.assign(lg, vector<int>(m));
        st[0] = vals;
        for (int k = 1; k < lg; k++) {
            int len = 1 << (k - 1);
            for (int i = 0; i + (1 << k) <= m; i++) {
                st[k][i] = min(st[k - 1][i], st[k - 1][i + len]);
            }
        }
    }

    int queryMin(int l, int r) const {
        int k = 31 - __builtin_clz(r - l + 1);
        return min(st[k][l], st[k][r - (1 << k) + 1]);
    }
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    Bucket buckets[MAXB];
    vector<int> vals[MAXB];
    for (int i = 1; i <= n; i++) {
        int x; cin >> x;
        int b = 31 - __builtin_clz(x);
        buckets[b].pos.push_back(i);
        vals[b].push_back(x);
    }
    for (int b = 0; b < MAXB; b++) buckets[b].build(vals[b]);

    while (q--) {
        int a, bnd; cin >> a >> bnd;
        long long cur = 0;
        for (int b = 0; b < MAXB; b++) {
            if ((1LL << b) > cur + 1) break;
            const auto& bk = buckets[b];
            if (bk.pos.empty()) continue;
            int li = (int)(lower_bound(bk.pos.begin(), bk.pos.end(), a) - bk.pos.begin());
            int ri = (int)(upper_bound(bk.pos.begin(), bk.pos.end(), bnd) - bk.pos.begin());
            if (li == ri) continue;
            if (cur + 1 >= (1LL << (b + 1)) - 1 || bk.queryMin(li, ri - 1) <= cur + 1) {
                cur += bk.pref[ri] - bk.pref[li];
            } else {
                break;
            }
        }
        cout << cur + 1 << '\n';
    }
    return 0;
}
