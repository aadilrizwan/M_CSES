// Problem: Increasing Array Queries
// Problem Link: https://cses.fi/problemset/task/2416
// Approach: Offline right-to-left sweep maintaining a monotonic stack of raised constant blocks with prefix sums and binary search per query.
// TC: O((n + q) log n)
// SC: O(n + q)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    vector<long long> x(n + 1), pref(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> x[i];
        pref[i] = pref[i - 1] + x[i];
    }

    vector<vector<pair<int, int>>> qs(n + 1);
    for (int i = 0; i < q; i++) {
        int a, b; cin >> a >> b;
        qs[a].push_back({b, i});
    }

    // Stack stores {start_idx, val} with strictly decreasing start_idx.
    vector<int> stIdx;
    vector<long long> stVal, blockPref;
    stIdx.reserve(n + 2);
    stVal.reserve(n + 2);
    blockPref.reserve(n + 2);
    stIdx.push_back(n + 1);
    stVal.push_back((long long)4e18);
    blockPref.push_back(0);

    vector<long long> ans(q);
    for (int i = n; i >= 1; i--) {
        while (stIdx.size() > 1 && x[i] >= stVal.back()) {
            stIdx.pop_back();
            stVal.pop_back();
            blockPref.pop_back();
        }
        int r = stIdx.back() - 1;
        long long add = x[i] * (r - i + 1);
        stIdx.push_back(i);
        stVal.push_back(x[i]);
        blockPref.push_back(blockPref.back() + add);

        for (auto [b, id] : qs[i]) {
            // Find largest t such that stIdx[t] > b; then block t + 1 contains b.
            int lo = 0, hi = (int)stIdx.size() - 1;
            while (lo < hi) {
                int mid = (lo + hi + 1) >> 1;
                if (stIdx[mid] > b) lo = mid;
                else hi = mid - 1;
            }
            int t = lo + 1;
            long long raised = (blockPref.back() - blockPref[t]) + stVal[t] * (b - stIdx[t] + 1);
            ans[id] = raised - (pref[b] - pref[i - 1]);
        }
    }

    for (int i = 0; i < q; i++) cout << ans[i] << '\n';
    return 0;
}
