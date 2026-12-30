// Problem: Programmers and Artists
// Problem Link: https://cses.fi/problemset/task/2426
// Approach: Sort applicants by (x - y) descending; try every split point combining the best a programmers from the prefix and best b artists from the suffix via min-heaps.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int a, b, n;
    cin >> a >> b >> n;
    vector<pair<long long, long long>> v(n);
    for (int i = 0; i < n; i++) cin >> v[i].first >> v[i].second;

    sort(v.begin(), v.end(), [](const auto& p, const auto& q) {
        return (p.first - p.second) > (q.first - q.second);
    });

    vector<long long> pref(n + 1, 0), suff(n + 1, 0);
    if (a > 0) {
        priority_queue<long long, vector<long long>, greater<long long>> pq;
        long long sum = 0;
        for (int i = 0; i < n; i++) {
            pq.push(v[i].first);
            sum += v[i].first;
            if ((int)pq.size() > a) {
                sum -= pq.top();
                pq.pop();
            }
            pref[i + 1] = sum;
        }
    }
    if (b > 0) {
        priority_queue<long long, vector<long long>, greater<long long>> pq;
        long long sum = 0;
        for (int i = n - 1; i >= 0; i--) {
            pq.push(v[i].second);
            sum += v[i].second;
            if ((int)pq.size() > b) {
                sum -= pq.top();
                pq.pop();
            }
            suff[i] = sum;
        }
    }

    long long ans = 0;
    for (int k = a; k <= n - b; k++) {
        ans = max(ans, pref[k] + suff[k]);
    }
    cout << ans << '\n';
    return 0;
}
