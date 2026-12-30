// Problem: Hidden Integer
// Problem Link: https://cses.fi/problemset/task/3112
// Approach: Binary search over [1, 10^9] using at most 30 queries of "? y".
// TC: O(log V)
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long lo = 1, hi = 1000000000LL;
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        cout << "? " << mid << endl;
        string res;
        if (!(cin >> res)) return 0;
        if (res == "YES") lo = mid + 1;
        else hi = mid;
    }

    cout << "! " << lo << endl;
    return 0;
}
