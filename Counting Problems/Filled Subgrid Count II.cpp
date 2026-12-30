// Problem: Filled Subgrid Count II
// Problem Link: https://cses.fi/problemset/task/3414
// Approach: Maintain consecutive vertical heights per column and count rectangles ending at each cell with a monotonic stack reset on letter change.
// TC: O(n^2)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<long long> ans(k, 0);
    string prev_row, cur_row;
    vector<int> h(n, 0);
    vector<pair<int, int>> st;
    st.reserve(n);

    for (int i = 0; i < n; i++) {
        cin >> cur_row;
        long long cur_sum = 0;
        st.clear();
        for (int j = 0; j < n; j++) {
            char ch = cur_row[j];
            if (i > 0 && prev_row[j] == ch) {
                h[j]++;
            } else {
                h[j] = 1;
            }
            if (j > 0 && cur_row[j - 1] != ch) {
                st.clear();
                cur_sum = 0;
            }
            int cnt = 1;
            while (!st.empty() && st.back().first >= h[j]) {
                cur_sum -= 1LL * st.back().first * st.back().second;
                cnt += st.back().second;
                st.pop_back();
            }
            st.emplace_back(h[j], cnt);
            cur_sum += 1LL * h[j] * cnt;
            ans[ch - 'A'] += cur_sum;
        }
        swap(prev_row, cur_row);
    }

    for (int i = 0; i < k; i++) {
        cout << ans[i] << '\n';
    }
    return 0;
}
