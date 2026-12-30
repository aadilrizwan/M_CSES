// Problem: Border Subgrid Count I
// Problem Link: https://cses.fi/problemset/task/3417
// Approach: Precompute max consecutive same-letter arms (right/down and left/up), then sweep each main diagonal counting valid (top-left, bottom-right) pairs with per-letter Fenwick trees (tracking active count so each query needs at most one BIT lookup) and expiration lists.
// TC: O(n^2 log n)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<string> g(n);
    for (int i = 0; i < n; i++) cin >> g[i];

    vector<int16_t> tl(n * n), br(n * n);
    vector<int16_t> up(n, 0);

    for (int r = 0; r < n; r++) {
        int16_t left = 0;
        const string& row = g[r];
        int16_t* bp = br.data() + r * n;
        for (int c = 0; c < n; c++) {
            char ch = row[c];
            left = (c > 0 && row[c - 1] == ch) ? left + 1 : 1;
            up[c] = (r > 0 && g[r - 1][c] == ch) ? up[c] + 1 : 1;
            bp[c] = min(left, up[c]);
        }
    }

    vector<int16_t> dn(n, 0);
    for (int r = n - 1; r >= 0; r--) {
        int16_t rt = 0;
        const string& row = g[r];
        int16_t* tp = tl.data() + r * n;
        for (int c = n - 1; c >= 0; c--) {
            char ch = row[c];
            rt = (c + 1 < n && row[c + 1] == ch) ? rt + 1 : 1;
            dn[c] = (r + 1 < n && g[r + 1][c] == ch) ? dn[c] + 1 : 1;
            tp[c] = min(rt, dn[c]);
        }
    }

    vector<long long> ans(k, 0);
    int stride = n + 1;
    vector<int> bit(k * stride, 0);
    vector<int> active(k, 0);
    vector<int> head(n + 1, -1), nxt_exp(n), exp_ch(n);
    vector<int> used;
    used.reserve(n);

    for (int d = -(n - 1); d <= n - 1; d++) {
        int r0 = max(0, d);
        int c0 = max(0, -d);
        int len = n - max(r0, c0);

        for (int i = 0; i < len; i++) {
            for (int e = head[i]; e != -1; e = nxt_exp[e]) {
                int ech = exp_ch[e];
                active[ech]--;
                int* bptr = bit.data() + ech * stride;
                for (int idx = e + 1; idx <= len; idx += idx & -idx) bptr[idx]--;
            }
            head[i] = -1;

            int r = r0 + i;
            int c = c0 + i;
            int ch = g[r][c] - 'A';
            int t = tl[r * n + c];
            int b = br[r * n + c];

            ans[ch]++;
            if (b > 1 && active[ch] > 0) {
                int l = i - b + 1;
                if (l <= 0) {
                    ans[ch] += active[ch];
                } else {
                    int* bptr = bit.data() + ch * stride;
                    int s = 0;
                    for (int idx = l; idx > 0; idx -= idx & -idx) s += bptr[idx];
                    ans[ch] += active[ch] - s;
                }
            }

            if (t > 1) {
                active[ch]++;
                int* bptr = bit.data() + ch * stride;
                for (int idx = i + 1; idx <= len; idx += idx & -idx) bptr[idx]++;
                used.push_back(i);
                exp_ch[i] = ch;
                int epos = i + t;
                if (epos < len) {
                    nxt_exp[i] = head[epos];
                    head[epos] = i;
                }
            }
        }

        for (int i : used) {
            int ch = exp_ch[i];
            int* bptr = bit.data() + ch * stride;
            for (int idx = i + 1; idx <= len; idx += idx & -idx) bptr[idx] = 0;
            active[ch] = 0;
        }
        used.clear();
    }

    for (int i = 0; i < k; i++) {
        cout << ans[i] << '\n';
    }
    return 0;
}
