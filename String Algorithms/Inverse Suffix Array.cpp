// Problem: Inverse Suffix Array
// Problem Link: https://cses.fi/problemset/task/3225
// Approach: Greedy character assignment checking adjacent suffix ranks at offset +1
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> sa(n), rnk(n + 1, -1);
    for (int i = 0; i < n; ++i) {
        cin >> sa[i];
        --sa[i];
        rnk[sa[i]] = i;
    }

    string s(n, 'a');
    int cur = 0;
    s[sa[0]] = 'a';
    for (int i = 1; i < n; ++i) {
        if (rnk[sa[i - 1] + 1] > rnk[sa[i] + 1]) {
            ++cur;
        }
        if (cur >= 26) {
            cout << -1 << '\n';
            return 0;
        }
        s[sa[i]] = char('a' + cur);
    }

    cout << s << '\n';
    return 0;
}
