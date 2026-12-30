// Problem: Distinct Subsequences
// Problem Link: https://cses.fi/problemset/task/1149
// Approach: Linear DP subtracting previous count before each character's last occurrence
// TC: O(n)
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    long long dp = 1;
    array<long long, 26> last{};
    for (char ch : s) {
        int c = ch - 'a';
        long long ndp = (2 * dp - last[c] + MOD) % MOD;
        last[c] = dp;
        dp = ndp;
    }

    cout << (dp - 1 + MOD) % MOD << '\n';
    return 0;
}
