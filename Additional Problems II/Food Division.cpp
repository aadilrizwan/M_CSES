// Problem: Food Division
// Problem Link: https://cses.fi/problemset/task/1189
// Approach: Express circular transfers via prefix sums of (a_i - b_i) shifted by a constant c; minimize sum |p_i - c| by choosing c as the median.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n), b(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) cin >> b[i];

    vector<long long> p(n);
    long long cur = 0;
    for (int i = 0; i < n; i++) {
        cur += a[i] - b[i];
        p[i] = cur;
    }
    sort(p.begin(), p.end());
    long long med = p[n / 2];
    long long ans = 0;
    for (long long x : p) ans += llabs(x - med);
    cout << ans << '\n';
    return 0;
}
