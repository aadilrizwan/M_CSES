// Problem: K Subset Sums II
// Problem Link: https://cses.fi/problemset/task/3109
// Approach: Sort array ascending and generate m-element combinations uniquely from (0..m-1) using a min-heap over (sum, cur, lim, prev) suffix-shift states.
// TC: O(n log n + k log k)
// SC: O(n + k)

#include <bits/stdc++.h>
using namespace std;

struct State {
    long long sum;
    int cur, lim, prev;
    bool operator>(const State& other) const {
        return sum > other.sum;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    sort(a.begin(), a.end());

    long long sum0 = 0;
    for (int i = 0; i < m; i++) sum0 += a[i];

    cout << sum0;
    int need = k - 1;
    if (need > 0 && m < n) {
        priority_queue<State, vector<State>, greater<State>> pq;
        pq.push({sum0 - a[m - 1] + a[m], m, n, m - 2});
        while (need > 0 && !pq.empty()) {
            State st = pq.top();
            pq.pop();
            cout << ' ' << st.sum;
            need--;
            if (st.cur + 1 < st.lim) {
                pq.push({st.sum - a[st.cur] + a[st.cur + 1], st.cur + 1, st.lim, st.prev});
            }
            if (st.prev >= 0) {
                pq.push({st.sum - a[st.prev] + a[st.prev + 1], st.prev + 1, st.cur, st.prev - 1});
            }
        }
    }
    cout << '\n';
    return 0;
}
