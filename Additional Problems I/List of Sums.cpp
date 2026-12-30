// Problem: List of Sums
// Problem Link: https://cses.fi/problemset/task/2414
// Approach: Sort B; B[0]=A[0]+A[1], B[1]=A[0]+A[2], and A[1]+A[2]=B[k] for some k in [2, n-1]. Try each candidate k to determine A[0..2], then greedily recover each remaining A[i] from the smallest remaining sum in a multiset minus A[0] and verify all new pair sums.
// TC: O(n^3 log n)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    int m = n * (n - 1) / 2;
    vector<long long> b(m);
    for (int i = 0; i < m; i++) cin >> b[i];
    sort(b.begin(), b.end());

    for (int k = 2; k < n; k++) {
        if (k > 2 && b[k] == b[k - 1]) continue;
        long long sum3 = b[0] + b[1] + b[k];
        if (sum3 & 1) continue;
        long long s = sum3 / 2;

        vector<long long> a(n);
        a[0] = s - b[k];
        a[1] = s - b[1];
        a[2] = s - b[0];
        if (a[0] < 1 || a[0] > a[1] || a[1] > a[2]) continue;

        multiset<long long> rem(b.begin(), b.end());
        rem.erase(rem.find(b[0]));
        rem.erase(rem.find(b[1]));
        rem.erase(rem.find(b[k]));

        bool ok = true;
        for (int i = 3; i < n; i++) {
            a[i] = *rem.begin() - a[0];
            if (a[i] < a[i - 1]) {
                ok = false;
                break;
            }
            for (int j = 0; j < i; j++) {
                auto it = rem.find(a[j] + a[i]);
                if (it == rem.end()) {
                    ok = false;
                    break;
                }
                rem.erase(it);
            }
            if (!ok) break;
        }

        if (ok) {
            for (int i = 0; i < n; i++) {
                if (i) cout << ' ';
                cout << a[i];
            }
            cout << '\n';
            return 0;
        }
    }

    return 0;
}
