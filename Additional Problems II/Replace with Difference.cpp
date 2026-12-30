// Problem: Replace with Difference
// Problem Link: https://cses.fi/problemset/task/3159
// Approach: Final value 0 is reachable iff the array can be partitioned into two equal-sum subsets; find a partition with bitset DP and simulate pairwise differences.
// TC: O(n * S / w)
// SC: O(S)

#include <bits/stdc++.h>
using namespace std;

const int MAXT = 500000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> x(n);
    int total = 0;
    for (int i = 0; i < n; i++) {
        cin >> x[i];
        total += x[i];
    }
    if (total & 1) {
        cout << -1 << '\n';
        return 0;
    }

    int target = total / 2;
    bitset<MAXT + 1> dp, nxt, diff;
    vector<int> first_use(target + 1, -1);
    dp[0] = 1;
    first_use[0] = -2;

    for (int i = 0; i < n; i++) {
        nxt = dp | (dp << x[i]);
        diff = nxt ^ dp;
        for (int s = (int)diff._Find_first(); s <= target; s = (int)diff._Find_next(s)) {
            first_use[s] = i;
        }
        dp = nxt;
        if (dp[target]) break;
    }

    if (!dp[target]) {
        cout << -1 << '\n';
        return 0;
    }

    vector<int> inA(n, 0);
    int cur = target;
    while (cur > 0) {
        int idx = first_use[cur];
        inA[idx] = 1;
        cur -= x[idx];
    }

    vector<int> A, B;
    for (int i = 0; i < n; i++) {
        if (inA[i]) A.push_back(x[i]);
        else B.push_back(x[i]);
    }

    int zeros = 0;
    while (!A.empty() && !B.empty()) {
        int a = A.back(); A.pop_back();
        int b = B.back(); B.pop_back();
        cout << a << ' ' << b << '\n';
        if (a > b) A.push_back(a - b);
        else if (b > a) B.push_back(b - a);
        else zeros++;
    }
    for (int i = 1; i < zeros; i++) {
        cout << "0 0\n";
    }
    return 0;
}
