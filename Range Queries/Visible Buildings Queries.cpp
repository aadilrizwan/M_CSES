// Problem: Visible Buildings Queries
// Problem Link: https://cses.fi/problemset/task/3304
// Approach: Monotonic stack to find next strictly taller building, then binary lifting to jump within [a, b].
// TC: O((n + q) log n)
// SC: O(n log n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    vector<int> h(n + 1);
    for (int i = 1; i <= n; i++) cin >> h[i];

    const int LOG = 18;
    vector<vector<int>> up(LOG, vector<int>(n + 2, n + 1));
    vector<int> st;
    for (int i = n; i >= 1; i--) {
        while (!st.empty() && h[st.back()] <= h[i]) st.pop_back();
        up[0][i] = st.empty() ? n + 1 : st.back();
        st.push_back(i);
    }
    for (int k = 1; k < LOG; k++) {
        for (int i = 1; i <= n; i++) {
            up[k][i] = up[k - 1][up[k - 1][i]];
        }
    }

    while (q--) {
        int a, b; cin >> a >> b;
        int cur = a, ans = 1;
        for (int k = LOG - 1; k >= 0; k--) {
            if (up[k][cur] <= b) {
                cur = up[k][cur];
                ans += 1 << k;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
