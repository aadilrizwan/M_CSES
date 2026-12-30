// Problem: Towers
// Problem Link: https://cses.fi/problemset/task/1073
// Approach: Greedy patience sorting; place each cube on the smallest tower top strictly greater than it.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    vector<int> tops;
    for (int i = 0; i < n; i++) {
        int k; cin >> k;
        auto it = upper_bound(tops.begin(), tops.end(), k);
        if (it == tops.end()) tops.push_back(k);
        else *it = k;
    }
    cout << tops.size() << "\n";
    return 0;
}
