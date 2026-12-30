// Problem: Maximum Building II
// Problem Link: https://cses.fi/problemset/task/1148
// Approach: Sweep rows maintaining histogram heights, use a monotone stack to get each bar's span [L+1, R-1], accumulate width trapezoids in a 2nd-difference array, then suffix-sum over heights.
// TC: O(nm)
// SC: O(nm)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<string> g(n);
    for (int i = 0; i < n; i++) cin >> g[i];

    vector<int> h(m, 0), L(m), R(m);
    vector<vector<int>> d2(n + 2, vector<int>(m + 3, 0));
    vector<int> st;
    st.reserve(m);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (g[i][j] == '.') h[j]++;
            else h[j] = 0;
        }
        st.clear();
        for (int j = 0; j < m; j++) {
            while (!st.empty() && h[st.back()] >= h[j]) st.pop_back();
            L[j] = st.empty() ? -1 : st.back();
            st.push_back(j);
        }
        st.clear();
        for (int j = m - 1; j >= 0; j--) {
            while (!st.empty() && h[st.back()] > h[j]) st.pop_back();
            R[j] = st.empty() ? m : st.back();
            st.push_back(j);
        }
        for (int j = 0; j < m; j++) {
            if (h[j] == 0) continue;
            int a = j - L[j];
            int b = R[j] - j;
            if (a > b) swap(a, b);
            int H = h[j];
            d2[H][1] += 1;
            d2[H][a + 1] -= 1;
            d2[H][b + 1] -= 1;
            d2[H][a + b + 1] += 1;
        }
    }

    for (int H = n; H >= 1; H--) {
        int d1 = 0, val = 0;
        for (int w = 1; w <= m; w++) {
            d1 += d2[H][w];
            val += d1;
            d2[H][w] = val + d2[H + 1][w];
        }
    }

    for (int H = 1; H <= n; H++) {
        for (int w = 1; w <= m; w++) {
            if (w > 1) cout << ' ';
            cout << d2[H][w];
        }
        cout << '\n';
    }
    return 0;
}
