// Problem: All Subarray Xors
// Problem Link: https://cses.fi/problemset/task/3233
// Approach: Self XOR convolution of prefix XOR frequencies using FWHT; check duplicates for 0.
// TC: O(n + V log V)
// SC: O(V)

#include <bits/stdc++.h>
using namespace std;

static void fwht(vector<long long>& a, bool inv) {
    int n = (int)a.size();
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += len << 1) {
            for (int j = 0; j < len; ++j) {
                long long u = a[i + j], v = a[i + j + len];
                a[i + j] = u + v;
                a[i + j + len] = u - v;
            }
        }
    }
    if (inv) {
        for (long long& x : a) x /= n;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> pref(n + 1, 0);
    int mx = 0;
    for (int i = 1; i <= n; ++i) {
        int x;
        cin >> x;
        pref[i] = pref[i - 1] ^ x;
        mx = max(mx, pref[i]);
    }

    int m = 1;
    while (m <= mx) m <<= 1;

    vector<long long> a(m, 0);
    bool has_zero = false;
    for (int v : pref) {
        if (++a[v] >= 2) has_zero = true;
    }

    fwht(a, false);
    for (long long& v : a) v *= v;
    fwht(a, true);

    vector<int> ans;
    if (has_zero) ans.push_back(0);
    for (int v = 1; v < m; ++v) {
        if (a[v] > 0) ans.push_back(v);
    }

    cout << ans.size() << '\n';
    for (size_t i = 0; i < ans.size(); ++i) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
