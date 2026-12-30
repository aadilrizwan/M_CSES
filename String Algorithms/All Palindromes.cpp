// Problem: All Palindromes
// Problem Link: https://cses.fi/problemset/task/3138
// Approach: Manacher's algorithm with two-pointer sweep for earliest covering center
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = (int)s.size();

    vector<int> d1(n, 0), d2(n, 0);
    for (int i = 0, l = 0, r = -1; i < n; ++i) {
        int k = (i > r) ? 1 : min(d1[l + r - i], r - i + 1);
        while (0 <= i - k && i + k < n && s[i - k] == s[i + k]) ++k;
        d1[i] = k--;
        if (i + k > r) {
            l = i - k;
            r = i + k;
        }
    }
    for (int i = 0, l = 0, r = -1; i < n; ++i) {
        int k = (i > r) ? 0 : min(d2[l + r - i + 1], r - i + 1);
        while (0 <= i - k - 1 && i + k < n && s[i - k - 1] == s[i + k]) ++k;
        d2[i] = k--;
        if (i + k > r) {
            l = i - k - 1;
            r = i + k;
        }
    }

    vector<int> ans(n, 1);
    int p = 0, q = 0;
    for (int r = 0; r < n; ++r) {
        while (p + d1[p] - 1 < r) ++p;
        ans[r] = max(ans[r], 2 * (r - p) + 1);

        while (q <= r && q + d2[q] - 1 < r) ++q;
        if (q <= r) ans[r] = max(ans[r], 2 * (r - q + 1));
    }

    for (int i = 0; i < n; ++i) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
