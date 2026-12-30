// Problem: Coin Arrangement
// Problem Link: https://cses.fi/problemset/task/2180
// Approach: Sweep columns left to right tracking top and bottom excess/deficit; cancel opposite signs vertically within the column, then push the rest horizontally.
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n), b(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) cin >> b[i];

    long long top = 0, bot = 0, ans = 0;
    for (int i = 0; i < n; i++) {
        top += a[i] - 1;
        bot += b[i] - 1;
        if ((top > 0 && bot < 0) || (top < 0 && bot > 0)) {
            long long mv = min(llabs(top), llabs(bot));
            ans += mv;
            if (top > 0) {
                top -= mv;
                bot += mv;
            } else {
                top += mv;
                bot -= mv;
            }
        }
        ans += llabs(top) + llabs(bot);
    }
    cout << ans << '\n';
    return 0;
}
