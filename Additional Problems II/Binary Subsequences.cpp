// Problem: Binary Subsequences
// Problem Link: https://cses.fi/problemset/task/2430
// Approach: Distinct subsequences map to coprime pairs (x, y) with x + y = n + 2 via Euclidean steps; minimize length over all coprime pairs and reconstruct.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    int s = n + 2;
    int best_len = INT_MAX, best_x = 1;
    for (int x = 1; x * 2 <= s; x++) {
        int y = s - x;
        int a = x, b = y, len = 0;
        while (b > 0) {
            len += a / b;
            int r = a % b;
            a = b;
            b = r;
        }
        if (a == 1 && len - 1 < best_len) {
            best_len = len - 1;
            best_x = x;
        }
    }

    int x = best_x, y = s - best_x;
    string ans;
    ans.reserve(best_len);
    while (x > 1 || y > 1) {
        if (x > y) {
            ans.push_back('0');
            x -= y;
        } else {
            ans.push_back('1');
            y -= x;
        }
    }
    reverse(ans.begin(), ans.end());
    cout << ans << '\n';
    return 0;
}
