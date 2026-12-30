// Problem: Maximum Building I
// Problem Link: https://cses.fi/problemset/task/1147
// Approach: Maintain consecutive empty cell heights per column across rows and compute the largest rectangle in each row's histogram with a monotonic stack.
// TC: O(n * m)
// SC: O(m)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<int> h(m + 1, 0);
    vector<int> st;
    st.reserve(m + 1);
    int ans = 0;

    for (int i = 0; i < n; i++) {
        string row;
        cin >> row;
        for (int j = 0; j < m; j++) {
            h[j] = (row[j] == '*') ? 0 : h[j] + 1;
        }
        st.clear();
        for (int j = 0; j <= m; j++) {
            while (!st.empty() && h[st.back()] >= h[j]) {
                int height = h[st.back()];
                st.pop_back();
                int width = st.empty() ? j : (j - st.back() - 1);
                ans = max(ans, height * width);
            }
            st.push_back(j);
        }
    }

    cout << ans << '\n';
    return 0;
}
