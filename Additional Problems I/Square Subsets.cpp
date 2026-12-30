// Problem: Square Subsets
// Problem Link: https://cses.fi/problemset/task/3193
// Approach: Each number <= 5000 has at most one prime factor > 70 and only 19 primes <= 70. Group elements by their large prime factor (replacing each group {m_1..m_t} with {m_2^m_1..m_t^m_1} to enforce even count), insert the 19-bit parity masks into an F_2 XOR basis, and output 2^(total_vectors - rank) mod 10^9+7.
// TC: O(n * sqrt(max_x) + n * 19)
// SC: O(n + max_x)

#include <bits/stdc++.h>
using namespace std;

static constexpr int MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const vector<int> small_primes = {
        2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67
    };
    const int P = (int)small_primes.size(); // 19

    int n;
    cin >> n;

    int basis[19]{};
    int rank = 0;
    int total_vecs = 0;

    auto insert_vec = [&](int x) {
        total_vecs++;
        for (int b = P - 1; b >= 0; b--) {
            if (!(x & (1 << b))) continue;
            if (!basis[b]) {
                basis[b] = x;
                rank++;
                return;
            }
            x ^= basis[b];
        }
    };

    vector<int> first_large(5001, -1);

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        int mask = 0;
        int rem = x;
        for (int j = 0; j < P; j++) {
            int p = small_primes[j];
            int parity = 0;
            while (rem % p == 0) {
                rem /= p;
                parity ^= 1;
            }
            if (parity) mask |= (1 << j);
        }
        if (rem == 1) {
            insert_vec(mask);
        } else {
            if (first_large[rem] == -1) {
                first_large[rem] = mask;
            } else {
                insert_vec(mask ^ first_large[rem]);
            }
        }
    }

    int ans = 1;
    int exp = total_vecs - rank;
    for (int i = 0; i < exp; i++) {
        ans = (ans * 2) % MOD;
    }

    cout << ans << '\n';
    return 0;
}
