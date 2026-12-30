// Problem: All Letter Subgrid Count II
// Problem Link: https://cses.fi/problemset/task/3416
// Approach: Fix top and bottom rows, maintain column letter bitmasks, and count subarrays with bitwise OR equal to all letters using an optimized two-stack sliding queue (SWAG) with early exit once all columns cover every letter.
// TC: O(n^3)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    uint32_t all = (1u << k) - 1;

    vector<uint32_t> g(n * n);
    string row;
    for (int i = 0; i < n; i++) {
        cin >> row;
        uint32_t* p = g.data() + i * n;
        for (int j = 0; j < n; j++) {
            p[j] = 1u << (row[j] - 'A');
        }
    }

    vector<uint32_t> col(n), fOR(n + 1);
    long long ans = 0;
    long long all_pairs = 1LL * n * (n + 1) / 2;

    for (int r1 = 0; r1 < n; r1++) {
        fill(col.begin(), col.end(), 0u);
        uint32_t total_or = 0;
        int full_cols = 0;
        for (int r2 = r1; r2 < n; r2++) {
            const uint32_t* p = g.data() + r2 * n;
            for (int c = 0; c < n; c++) {
                uint32_t prev = col[c];
                if (prev == all) continue;
                uint32_t nw = prev | p[c];
                col[c] = nw;
                total_or |= nw;
                if (nw == all) full_cols++;
            }
            if (total_or != all) continue;
            if (full_cols == n) {
                ans += 1LL * (n - r2) * all_pairs;
                break;
            }

            int l = 0, mid = 0;
            uint32_t bOR = 0;
            for (int r = 0; r < n; r++) {
                bOR |= col[r];
                if (bOR == all) {
                    uint32_t acc = 0;
                    int i = r;
                    while (true) {
                        acc |= col[i];
                        if (acc == all) {
                            l = i + 1;
                            break;
                        }
                        fOR[i] = acc;
                        i--;
                    }
                    mid = r + 1;
                    bOR = 0;
                } else {
                    while (l < mid && (fOR[l] | bOR) == all) l++;
                }
                ans += l;
            }
        }
    }

    cout << ans << '\n';
    return 0;
}
