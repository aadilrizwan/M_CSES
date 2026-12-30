// Problem: Josephus Problem I
// Problem Link: https://cses.fi/problemset/task/2162
// Approach: Simulate the circle using a queue, moving the skipped child to the back each step.
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    queue<int> q;
    for (int i = 1; i <= n; i++) q.push(i);
    bool skip = true;
    bool first = true;
    while (!q.empty()) {
        int x = q.front(); q.pop();
        if (skip) {
            q.push(x);
        } else {
            if (!first) cout << ' ';
            cout << x;
            first = false;
        }
        skip = !skip;
    }
    cout << "\n";
    return 0;
}
