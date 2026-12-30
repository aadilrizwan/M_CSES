// Problem: Longest Palindrome
// Problem Link: https://cses.fi/problemset/task/1111
// Approach: Manacher's algorithm for odd and even palindromes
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

    int best_len = 0, best_pos = 0;
    for (int i = 0; i < n; ++i) {
        int len1 = 2 * d1[i] - 1;
        if (len1 > best_len) {
            best_len = len1;
            best_pos = i - d1[i] + 1;
        }
        int len2 = 2 * d2[i];
        if (len2 > best_len) {
            best_len = len2;
            best_pos = i - d2[i];
        }
    }

    cout << s.substr(best_pos, best_len) << '\n';
    return 0;
}
