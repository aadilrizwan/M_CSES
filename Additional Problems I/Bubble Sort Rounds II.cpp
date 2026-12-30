// Problem: Bubble Sort Rounds II
// Problem Link: https://cses.fi/problemset/task/3152
// Approach: By the 0-1 principle, k rounds of bubble sort are equivalent to sliding a window of size k+1 across the array using a min-heap, repeatedly extracting the minimum element.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    int win = (int)min<long long>(k + 1, n);
    priority_queue<int, vector<int>, greater<int>> pq;
    for (int i = 0; i < win; i++) pq.push(a[i]);

    for (int i = 0; i < n; i++) {
        if (i) cout << ' ';
        cout << pq.top();
        pq.pop();
        if (i + win < n) pq.push(a[i + win]);
    }
    cout << '\n';
    return 0;
}
