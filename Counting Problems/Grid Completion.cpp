// Problem: Grid Completion
// Problem Link: https://cses.fi/problemset/task/2429
// Approach: Classify rows/cols by which of {A, B} are missing; apply inclusion-exclusion over k collisions in empty-empty cells and independent inclusions over forbidden B-cells (for A) and A-cells (for B).
// TC: O(n^2)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

long long modpow(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<string> g(n);
    vector<bool> rA(n, false), rB(n, false), cA(n, false), cB(n, false);

    for (int r = 0; r < n; r++) {
        cin >> g[r];
        for (int c = 0; c < n; c++) {
            if (g[r][c] == 'A') {
                rA[r] = true;
                cA[c] = true;
            } else if (g[r][c] == 'B') {
                rB[r] = true;
                cB[c] = true;
            }
        }
    }

    int r_onlyA = 0, r_onlyB = 0, r_empty = 0;
    int c_onlyA = 0, c_onlyB = 0, c_empty = 0;
    for (int i = 0; i < n; i++) {
        if (rA[i] && !rB[i]) r_onlyA++;
        else if (!rA[i] && rB[i]) r_onlyB++;
        else if (!rA[i] && !rB[i]) r_empty++;

        if (cA[i] && !cB[i]) c_onlyA++;
        else if (!cA[i] && cB[i]) c_onlyB++;
        else if (!cA[i] && !cB[i]) c_empty++;
    }

    // x = existing 'B' cells whose row and col both need 'A'
    // y = existing 'A' cells whose row and col both need 'B'
    int x = 0, y = 0;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (g[r][c] == 'B' && !rA[r] && !cA[c]) x++;
            if (g[r][c] == 'A' && !rB[r] && !cB[c]) y++;
        }
    }

    int nA = r_onlyB + r_empty;
    int nB = r_onlyA + r_empty;

    vector<long long> fact(n + 1), invfact(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[n] = modpow(fact[n], MOD - 2);
    for (int i = n; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;

    auto C = [&](int a, int b) -> long long {
        if (b < 0 || b > a) return 0;
        return fact[a] * invfact[b] % MOD * invfact[a - b] % MOD;
    };

    long long ans = 0;
    int klim = min(r_empty, c_empty);
    for (int k = 0; k <= klim; k++) {
        long long sumA = 0;
        for (int i = 0; i <= x; i++) {
            long long t = C(x, i) * fact[nA - i - k] % MOD;
            if (i & 1) {
                sumA -= t;
                if (sumA < 0) sumA += MOD;
            } else {
                sumA += t;
                if (sumA >= MOD) sumA -= MOD;
            }
        }
        long long sumB = 0;
        for (int j = 0; j <= y; j++) {
            long long t = C(y, j) * fact[nB - j - k] % MOD;
            if (j & 1) {
                sumB -= t;
                if (sumB < 0) sumB += MOD;
            } else {
                sumB += t;
                if (sumB >= MOD) sumB -= MOD;
            }
        }
        long long term = C(r_empty, k) * C(c_empty, k) % MOD * fact[k] % MOD;
        term = term * sumA % MOD * sumB % MOD;
        if (k & 1) {
            ans -= term;
            if (ans < 0) ans += MOD;
        } else {
            ans += term;
            if (ans >= MOD) ans -= MOD;
        }
    }

    cout << ans << '\n';
    return 0;
}
