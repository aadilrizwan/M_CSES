// Problem: GCD Subsets
// Problem Link: https://cses.fi/problemset/task/3161
// Approach: Count multiples of each k, compute non-empty subsets whose GCD is a multiple of k as 2^mul[k] - 1, and subtract answers for proper multiples from n down to 1.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

static constexpr int MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> cnt(n + 1, 0);
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        cnt[x]++;
    }

    vector<int> pow2(n + 1, 1);
    for (int i = 1; i <= n; i++) {
        pow2[i] = pow2[i - 1] * 2;
        if (pow2[i] >= MOD) pow2[i] -= MOD;
    }

    vector<int> ans(n + 1, 0);
    for (int k = n; k >= 1; k--) {
        int mul = 0;
        for (int j = k; j <= n; j += k) mul += cnt[j];
        int ways = pow2[mul] - 1;
        if (ways < 0) ways += MOD;
        for (int j = 2 * k; j <= n; j += k) {
            ways -= ans[j];
            if (ways < 0) ways += MOD;
        }
        ans[k] = ways;
    }

    for (int k = 1; k <= n; k++) {
        if (k > 1) cout << ' ';
        cout << ans[k];
    }
    cout << '\n';
    return 0;
}
