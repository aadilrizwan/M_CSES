// Problem: Sliding Window Sum
// Problem Link: https://cses.fi/problemset/task/3220
// Approach: Sliding window with two lockstep LCG generators for O(1) extra space.
// TC: O(n)
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    long long x, a, b, c;
    if (!(cin >> n >> k >> x >> a >> b >> c)) return 0;

    auto next_val = [&](long long cur) {
        return (a * cur + b) % c;
    };

    long long head = x, tail = x;
    long long win_sum = 0;
    for (int i = 0; i < k; ++i) {
        win_sum += head;
        head = next_val(head);
    }

    long long ans = win_sum;
    for (int i = k; i < n; ++i) {
        win_sum += head - tail;
        head = next_val(head);
        tail = next_val(tail);
        ans ^= win_sum;
    }

    cout << ans << '\n';
    return 0;
}
