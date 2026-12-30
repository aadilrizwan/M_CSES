// Problem: Permutation Order
// Problem Link: https://cses.fi/problemset/task/3397
// Approach: Factoradic (Lehmer code) conversion using precomputed factorials up to 20!
// TC: O(t * n^2)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long fact[21];
    fact[0] = 1;
    for (int i = 1; i <= 20; ++i) fact[i] = fact[i - 1] * i;

    int t;
    cin >> t;
    while (t--) {
        int type, n;
        cin >> type >> n;
        vector<int> avail(n);
        iota(avail.begin(), avail.end(), 1);

        if (type == 1) {
            long long k;
            cin >> k;
            --k;
            for (int i = n - 1; i >= 0; --i) {
                long long idx = k / fact[i];
                k %= fact[i];
                cout << avail[idx] << (i == 0 ? '\n' : ' ');
                avail.erase(avail.begin() + idx);
            }
        } else {
            long long k = 1;
            for (int i = 0; i < n; ++i) {
                int x;
                cin >> x;
                int idx = int(find(avail.begin(), avail.end(), x) - avail.begin());
                k += idx * fact[n - 1 - i];
                avail.erase(avail.begin() + idx);
            }
            cout << k << '\n';
        }
    }
    return 0;
}
