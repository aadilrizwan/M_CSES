// Problem: Nearest Smaller Values
// Problem Link: https://cses.fi/problemset/task/1645
// Approach: Monotonic increasing stack storing (value, 1-based index).
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    stack<pair<int, int>> st;
    for (int i = 1; i <= n; i++) {
        int x; cin >> x;
        while (!st.empty() && st.top().first >= x) st.pop();
        cout << (st.empty() ? 0 : st.top().second) << (i == n ? '\n' : ' ');
        st.push({x, i});
    }
    return 0;
}
