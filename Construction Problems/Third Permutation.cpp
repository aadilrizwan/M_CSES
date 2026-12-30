// Problem: Third Permutation
// Problem Link: https://cses.fi/problemset/task/3422
// Approach: Impossible for n=2. For n>=3, a valid permutation exists by Hall's theorem; greedy shuffle finds one in ~e^2 expected trials.
// TC: O(n) expected
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    vector<int> a(n), b(n), c(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) cin >> b[i];
    if (n == 2) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    iota(c.begin(), c.end(), 1);
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    while (true) {
        shuffle(c.begin(), c.end(), rng);
        bool ok = true;
        for (int i = 0; i < n; i++) {
            if (c[i] == a[i] || c[i] == b[i]) {
                ok = false;
                break;
            }
        }
        if (ok) break;
    }
    for (int i = 0; i < n; i++) cout << c[i] << (i + 1 == n ? '\n' : ' ');
    return 0;
}
