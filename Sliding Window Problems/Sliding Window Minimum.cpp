// Problem: Sliding Window Minimum
// Problem Link: https://cses.fi/problemset/task/3221
// Approach: Monotonic increasing deque stored in flat arrays with generated input.
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    long long x, a, b, c;
    if (!(cin >> n >> k >> x >> a >> b >> c)) return 0;

    vector<int> q_val(n), q_idx(n);
    int head = 0, tail = 0;

    long long cur = x;
    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        int v = (int)cur;
        while (head < tail && q_val[tail - 1] >= v) --tail;
        q_val[tail] = v;
        q_idx[tail] = i;
        ++tail;

        if (q_idx[head] <= i - k) ++head;
        if (i >= k - 1) ans ^= q_val[head];

        cur = (a * cur + b) % c;
    }

    cout << ans << '\n';
    return 0;
}
