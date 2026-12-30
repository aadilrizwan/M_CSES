// Problem: Corner Subgrid Check
// Problem Link: https://cses.fi/problemset/task/3360
// Approach: For each letter independently, store columns per row and track seen column pairs in a compact 64-bit bitset matrix; stop on the first collision.
// TC: O(k * n^2) worst-case with early exit (pigeonhole bound C(n, 2) per letter)
// SC: O(n^2 + n^2 / 64)

#include <bits/stdc++.h>
using namespace std;

static constexpr int MAXN = 3000;
static constexpr int MAXW = (MAXN + 63) / 64;
static uint64_t seen[MAXN][MAXW];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<string> grid(n);
    for (int i = 0; i < n; i++) cin >> grid[i];

    // Group row column indices per letter in flat CSR-like storage for cache efficiency
    vector<vector<int>> row_offsets(k, vector<int>(n + 1, 0));
    for (int r = 0; r < n; r++) {
        const string& s = grid[r];
        for (int c = 0; c < n; c++) {
            row_offsets[s[c] - 'A'][r + 1]++;
        }
    }
    vector<vector<uint16_t>> col_data(k);
    for (int ch = 0; ch < k; ch++) {
        for (int r = 0; r < n; r++) row_offsets[ch][r + 1] += row_offsets[ch][r];
        col_data[ch].resize(row_offsets[ch][n]);
    }
    vector<vector<int>> cur = row_offsets;
    for (int r = 0; r < n; r++) {
        const string& s = grid[r];
        for (int c = 0; c < n; c++) {
            int ch = s[c] - 'A';
            col_data[ch][cur[ch][r]++] = (uint16_t)c;
        }
    }

    int words = (n + 63) / 64;
    long long max_pairs = 1LL * n * (n - 1) / 2;

    for (int ch = 0; ch < k; ch++) {
        for (int u = 0; u < n; u++) {
            memset(seen[u], 0, (size_t)words * sizeof(uint64_t));
        }

        const auto& off = row_offsets[ch];
        const auto& cols = col_data[ch];
        bool ok = false;
        long long total_pairs = 0;

        for (int r = 0; r < n && !ok; r++) {
            int l = off[r], rr = off[r + 1];
            int sz = rr - l;
            if (sz < 2) continue;
            total_pairs += 1LL * sz * (sz - 1) / 2;
            if (total_pairs > max_pairs) {
                ok = true;
                break;
            }
            for (int i = l; i < rr && !ok; i++) {
                int u = cols[i];
                uint64_t* row = seen[u];
                for (int j = i + 1; j < rr; j++) {
                    int v = cols[j];
                    uint64_t& w = row[v >> 6];
                    uint64_t bit = 1ULL << (v & 63);
                    if (w & bit) {
                        ok = true;
                        break;
                    }
                    w |= bit;
                }
            }
        }

        cout << (ok ? "YES\n" : "NO\n");
    }

    return 0;
}
