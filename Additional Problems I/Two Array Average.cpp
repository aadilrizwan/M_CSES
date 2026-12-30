// Problem: Two Array Average
// Problem Link: https://cses.fi/problemset/task/3361
// Approach: Binary search the maximum average M; (PA[i]+PB[j])/(i+j) >= M iff max_i(PA[i]-M*i) + max_j(PB[j]-M*j) >= 0. Record the maximizing prefix lengths on each feasible step.
// TC: O(n log(max_val / eps))
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> pa(n + 1, 0), pb(n + 1, 0);
    long long mx = 0;
    for (int i = 1; i <= n; i++) {
        long long x;
        cin >> x;
        pa[i] = pa[i - 1] + x;
        mx = max(mx, x);
    }
    for (int i = 1; i <= n; i++) {
        long long x;
        cin >> x;
        pb[i] = pb[i - 1] + x;
        mx = max(mx, x);
    }

    long double lo = 0.0L, hi = (long double)mx;
    int best_i = 1, best_j = 1;

    for (int iter = 0; iter < 65; iter++) {
        long double mid = (lo + hi) * 0.5L;
        int bi = 1, bj = 1;
        long double max_a = pa[1] - mid;
        long double max_b = pb[1] - mid;
        for (int i = 2; i <= n; i++) {
            long double va = pa[i] - mid * i;
            if (va > max_a) {
                max_a = va;
                bi = i;
            }
            long double vb = pb[i] - mid * i;
            if (vb > max_b) {
                max_b = vb;
                bj = i;
            }
        }
        if (max_a + max_b >= 0.0L) {
            best_i = bi;
            best_j = bj;
            lo = mid;
        } else {
            hi = mid;
        }
    }

    cout << best_i << ' ' << best_j << '\n';
    return 0;
}
