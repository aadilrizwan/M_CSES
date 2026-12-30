// Problem: Counting Bits
// Problem Link: https://cses.fi/problemset/task/1146
// Approach: Count set bits per bit position using periodicity of 2^(b+1) over [0, n].
// TC: O(log n)
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    if (!(cin >> n)) return 0;

    long long total = n + 1;
    long long ans = 0;
    for (int b = 0; b <= 50; ++b) {
        long long half = 1LL << b;
        if (half > n) break;
        long long period = half << 1;
        long long full_cycles = total / period;
        long long rem = total % period;
        ans += full_cycles * half + max(0LL, rem - half);
    }

    cout << ans << '\n';
    return 0;
}
