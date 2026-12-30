// Problem: Mountain Range
// Problem Link: https://cses.fi/problemset/task/3314
// Approach: Find nearest strictly taller mountain on left (L[i]) and right (R[i]) with monotonic stacks, then DP in descending height order.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    vector<int> h(n), L(n, -1), R(n, -1);
    for (int i = 0; i < n; i++) cin >> h[i];
    vector<int> st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && h[st.back()] <= h[i]) st.pop_back();
        if (!st.empty()) L[i] = st.back();
        st.push_back(i);
    }
    st.clear();
    for (int i = n - 1; i >= 0; i--) {
        while (!st.empty() && h[st.back()] <= h[i]) st.pop_back();
        if (!st.empty()) R[i] = st.back();
        st.push_back(i);
    }
    vector<int> idx(n);
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int a, int b) { return h[a] > h[b]; });
    vector<int> dp(n, 1);
    int ans = 1;
    for (int i : idx) {
        if (L[i] != -1) dp[i] = max(dp[i], dp[L[i]] + 1);
        if (R[i] != -1) dp[i] = max(dp[i], dp[R[i]] + 1);
        ans = max(ans, dp[i]);
    }
    cout << ans << "\n";
    return 0;
}
