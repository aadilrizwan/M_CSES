// Problem: Distinct Sums Grid
// Problem Link: https://cses.fi/problemset/task/3424
// Approach: Impossible for n <= 3. For n >= 4, start with a shuffled multiset of n copies of 1..n and resolve duplicate row/column sums via targeted swaps.
// TC: O(n^2) expected
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    if (n <= 3) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    vector<int> flat(n * n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) flat[i * n + j] = i + 1;
    }
    mt19937 rng(42);
    shuffle(flat.begin(), flat.end(), rng);
    vector<vector<int>> g(n, vector<int>(n));
    vector<int> row(n, 0), col(n, 0);
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            int v = flat[r * n + c];
            g[r][c] = v;
            row[r] += v;
            col[c] += v;
        }
    }
    int maxSum = n * n;
    vector<int> freq(maxSum + 1, 0);
    for (int x : row) freq[x]++;
    for (int x : col) freq[x]++;
    int dups = 0;
    for (int x = 0; x <= maxSum; x++) if (freq[x] > 1) dups += freq[x] - 1;

    // Collect indices (0..n-1 rows, n..2n-1 cols) with colliding sums
    auto delta = [&](int r1, int c1, int r2, int c2, int &dd) -> bool {
        int v1 = g[r1][c1], v2 = g[r2][c2];
        if (v1 == v2) return false;
        int d = v2 - v1;
        int oldVals[4] = {row[r1], row[r2], col[c1], col[c2]};
        int newVals[4] = {
            r1 != r2 ? row[r1] + d : row[r1],
            r1 != r2 ? row[r2] - d : row[r2],
            c1 != c2 ? col[c1] + d : col[c1],
            c1 != c2 ? col[c2] - d : col[c2]
        };
        // Track at most 8 distinct sums using a small fixed array
        pair<int, int> ch[8];
        int sz = 0;
        auto touch = [&](int val, int inc) {
            for (int i = 0; i < sz; i++) {
                if (ch[i].first == val) { ch[i].second += inc; return; }
            }
            ch[sz++] = {val, inc};
        };
        for (int i = 0; i < 4; i++) touch(oldVals[i], -1);
        for (int i = 0; i < 4; i++) touch(newVals[i], +1);
        dd = 0;
        for (int i = 0; i < sz; i++) {
            int o = freq[ch[i].first];
            int nw = o + ch[i].second;
            dd += (nw > 1 ? nw - 1 : 0) - (o > 1 ? o - 1 : 0);
        }
        return true;
    };

    auto apply = [&](int r1, int c1, int r2, int c2, int dd) {
        int v1 = g[r1][c1], v2 = g[r2][c2];
        int d = v2 - v1;
        freq[row[r1]]--; freq[row[r2]]--;
        freq[col[c1]]--; freq[col[c2]]--;
        if (r1 != r2) { row[r1] += d; row[r2] -= d; }
        if (c1 != c2) { col[c1] += d; col[c2] -= d; }
        freq[row[r1]]++; freq[row[r2]]++;
        freq[col[c1]]++; freq[col[c2]]++;
        swap(g[r1][c1], g[r2][c2]);
        dups += dd;
    };

    vector<int> bad;
    while (dups > 0) {
        bad.clear();
        for (int i = 0; i < n; i++) if (freq[row[i]] > 1) bad.push_back(i);
        for (int i = 0; i < n; i++) if (freq[col[i]] > 1) bad.push_back(n + i);
        int pick = bad[rng() % bad.size()];
        int r1, c1;
        if (pick < n) { r1 = pick; c1 = rng() % n; }
        else { r1 = rng() % n; c1 = pick - n; }
        int r2 = rng() % n, c2 = rng() % n;
        int dd = 0;
        if (!delta(r1, c1, r2, c2, dd)) continue;
        if (dd < 0 || (dd == 0 && (rng() % 10 == 0))) {
            apply(r1, c1, r2, c2, dd);
        }
    }

    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            cout << g[r][c] << (c + 1 == n ? '\n' : ' ');
        }
    }
    return 0;
}
