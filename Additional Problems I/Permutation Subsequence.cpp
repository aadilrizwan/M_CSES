// Problem: Permutation Subsequence
// Problem Link: https://cses.fi/problemset/task/3404
// Approach: Map common values of permutation b to their indices in permutation a; the LCS equals the LIS of this mapped sequence, reconstructed in O(min(n,m) log min(n,m)) via patience sorting.
// TC: O((n + m) log(min(n, m)))
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    int lim = min(n, m);

    vector<int> pos_a(n + 1, -1);
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        pos_a[x] = i;
    }

    vector<int> mapped, orig_val;
    mapped.reserve(lim);
    orig_val.reserve(lim);
    for (int j = 0; j < m; j++) {
        int x;
        cin >> x;
        if (x <= lim) {
            mapped.push_back(pos_a[x]);
            orig_val.push_back(x);
        }
    }

    int k = (int)mapped.size();
    vector<int> tails, tails_idx, parent(k, -1);
    for (int i = 0; i < k; i++) {
        int v = mapped[i];
        int p = (int)(lower_bound(tails.begin(), tails.end(), v) - tails.begin());
        if (p == (int)tails.size()) {
            tails.push_back(v);
            tails_idx.push_back(i);
        } else {
            tails[p] = v;
            tails_idx[p] = i;
        }
        if (p > 0) parent[i] = tails_idx[p - 1];
    }

    vector<int> ans;
    for (int cur = tails_idx.empty() ? -1 : tails_idx.back(); cur != -1; cur = parent[cur]) {
        ans.push_back(orig_val[cur]);
    }
    reverse(ans.begin(), ans.end());

    cout << ans.size() << '\n';
    for (size_t i = 0; i < ans.size(); i++) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
