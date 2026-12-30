// Problem: Subsets with Fixed Average
// Problem Link: https://cses.fi/problemset/task/3302
// Approach: Shift every element by -a so average equals a iff the subset sum is 0. Run 0/1 subset-sum DP tracking only the reachable sum interval bounded by remaining positive/negative totals, multiply by 2^(count of zeros), and subtract the empty subset.
// TC: O(n^2 * max_val)
// SC: O(n * max_val)

#include <bits/stdc++.h>
using namespace std;

static constexpr int MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, a;
    cin >> n >> a;

    vector<int> diffs;
    int zeros = 0;
    int rem_pos = 0, rem_neg = 0;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        int d = x - a;
        if (d == 0) zeros++;
        else {
            diffs.push_back(d);
            if (d > 0) rem_pos += d;
            else rem_neg -= d; // positive magnitude
        }
    }

    int off = min(rem_pos, rem_neg);
    vector<int> dp(2 * off + 1, 0);
    dp[off] = 1;
    int lo = 0, hi = 0;

    for (int d : diffs) {
        if (d > 0) {
            rem_pos -= d;
            int new_hi = min(hi + d, rem_neg);
            int start = min(hi, new_hi - d);
            for (int s = start; s >= lo; s--) {
                int v = dp[s + off];
                if (!v) continue;
                int& nxt = dp[s + d + off];
                nxt += v;
                if (nxt >= MOD) nxt -= MOD;
            }
            hi = new_hi;
        } else {
            int mag = -d;
            rem_neg -= mag;
            int new_lo = max(lo - mag, -rem_pos);
            int start = max(lo, new_lo + mag);
            for (int s = start; s <= hi; s++) {
                int v = dp[s + off];
                if (!v) continue;
                int& nxt = dp[s - mag + off];
                nxt += v;
                if (nxt >= MOD) nxt -= MOD;
            }
            lo = new_lo;
        }
        lo = max(lo, -rem_pos);
        hi = min(hi, rem_neg);
    }

    long long ans = dp[off];
    for (int i = 0; i < zeros; i++) ans = (ans * 2) % MOD;
    ans = (ans - 1 + MOD) % MOD;

    cout << ans << '\n';
    return 0;
}
