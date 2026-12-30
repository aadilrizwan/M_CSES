// Problem: Money Sums
// Problem Link: https://cses.fi/problemset/task/1745
// Approach: 0/1 subset sum DP over total possible sum (at most 10^5).
// TC: O(n * sum)
// SC: O(sum)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    vector<int> c(n);
    int maxSum = 0;
    for (int i = 0; i < n; i++) {
        cin >> c[i];
        maxSum += c[i];
    }
    vector<bool> can(maxSum + 1, false);
    can[0] = true;
    for (int coin : c) {
        for (int s = maxSum; s >= coin; s--) {
            if (can[s - coin]) can[s] = true;
        }
    }
    vector<int> ans;
    for (int s = 1; s <= maxSum; s++) {
        if (can[s]) ans.push_back(s);
    }
    cout << ans.size() << "\n";
    for (size_t i = 0; i < ans.size(); i++) {
        cout << ans[i] << (i + 1 == ans.size() ? '\n' : ' ');
    }
    return 0;
}
