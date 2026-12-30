// Problem: K Subset Sums I
// Problem Link: https://cses.fi/problemset/task/3108
// Approach: Start from sum of negative elements, convert all elements to absolute values, sort ascending, and extract k smallest subset sums using a min-heap.
// TC: O(n log n + k log k)
// SC: O(n + k)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<long long> a(n);
    long long base = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        if (a[i] < 0) {
            base += a[i];
            a[i] = -a[i];
        }
    }
    sort(a.begin(), a.end());

    cout << base;
    int need = k - 1;
    if (need > 0) {
        int m = min(n, k);
        using State = pair<long long, int>;
        priority_queue<State, vector<State>, greater<State>> pq;
        pq.push({a[0], 0});
        while (need > 0 && !pq.empty()) {
            auto [s, i] = pq.top();
            pq.pop();
            cout << ' ' << base + s;
            need--;
            if (i + 1 < m) {
                pq.push({s - a[i] + a[i + 1], i + 1});
                pq.push({s + a[i + 1], i + 1});
            }
        }
    }
    cout << '\n';
    return 0;
}
