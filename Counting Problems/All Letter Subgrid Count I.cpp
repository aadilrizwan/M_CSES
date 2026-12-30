// Problem: All Letter Subgrid Count I
// Problem Link: https://cses.fi/problemset/task/3415
// Approach: Level-by-level 2D square OR sparse table keeping only two levels in memory; resolve each cell's minimum valid side in [B+1, 2B] via binary search with left-neighbor lower bound hint, stopping as soon as all cells cover all letters.
// TC: O(n^2 log n)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    uint32_t all = (1u << k) - 1;

    vector<uint32_t> cur(n * n), nxt;
    string row;
    for (int i = 0; i < n; i++) {
        cin >> row;
        uint32_t* p = cur.data() + i * n;
        for (int j = 0; j < n; j++) {
            p[j] = 1u << (row[j] - 'A');
        }
    }

    long long ans = 0;
    if (k == 1) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                ans += n - max(i, j);
            }
        }
        cout << ans << '\n';
        return 0;
    }

    auto ok = [&](const uint32_t* cdata, int r, int c, int side, int B) -> bool {
        int off = side - B;
        const uint32_t* r0 = cdata + r * n + c;
        const uint32_t* r1 = r0 + off * n;
        return (r0[0] | r0[off] | r1[0] | r1[off]) == all;
    };

    for (int B = 1; B <= n; B <<= 1) {
        int B2 = B << 1;
        bool has_nxt = (B2 <= n);
        int lim = n - B;
        int lim2 = n - B2;
        const uint32_t* cdata = cur.data();

        if (has_nxt) {
            nxt.resize((lim2 + 1) * n);
            uint32_t* ndata = nxt.data();
            for (int r = 0; r <= lim2; r++) {
                const uint32_t* r0 = cdata + r * n;
                const uint32_t* r1 = r0 + B * n;
                uint32_t* dst = ndata + r * n;
                for (int c = 0; c <= lim2; c++) {
                    dst[c] = r0[c] | r0[c + B] | r1[c] | r1[c + B];
                }
            }
        }

        const uint32_t* ndata = has_nxt ? nxt.data() : nullptr;
        bool any_unfinished = false;

        for (int r = 0; r <= lim; r++) {
            const uint32_t* crow = cdata + r * n;
            const uint32_t* nrow = (has_nxt && r <= lim2) ? (ndata + r * n) : nullptr;
            int lb = 1;
            int max_s_row = n - r;
            for (int c = 0; c <= lim; c++) {
                if (crow[c] == all) {
                    lb = 1;
                    continue;
                }
                if (nrow && c <= lim2 && nrow[c] != all) {
                    any_unfinished = true;
                    lb = B2 + 1;
                    continue;
                }
                int max_s = min(max_s_row, n - c);
                int hi = min(B2, max_s);
                int lo = max(B + 1, lb - 1);
                if (lo > hi || !ok(cdata, r, c, hi, B)) {
                    lb = max_s + 1;
                    continue;
                }
                if (!ok(cdata, r, c, lo, B)) {
                    int L = lo + 1, R = hi;
                    while (L < R) {
                        int mid = (L + R) >> 1;
                        if (ok(cdata, r, c, mid, B)) R = mid;
                        else L = mid + 1;
                    }
                    lo = L;
                }
                ans += max_s - lo + 1;
                lb = lo;
            }
        }

        if (!has_nxt || !any_unfinished) break;
        cur.swap(nxt);
    }

    cout << ans << '\n';
    return 0;
}
