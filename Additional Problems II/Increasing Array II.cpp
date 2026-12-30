// Problem: Increasing Array II
// Problem Link: https://cses.fi/problemset/task/2132
// Approach: Slope trick maintaining breakpoints of the convex piecewise-linear DP cost function with a max-heap.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    priority_queue<long long> pq;
    long long ans = 0;
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        pq.push(x);
        pq.push(x);
        ans += pq.top() - x;
        pq.pop();
    }
    cout << ans << '\n';
    return 0;
}
