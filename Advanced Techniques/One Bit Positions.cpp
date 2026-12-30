// Problem: One Bit Positions
// Problem Link: https://cses.fi/problemset/task/2112
// Approach: Cross-correlate the binary string with itself via FFT (convolve s with reversed s) to count pairs at each distance k.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

using cd = complex<double>;
static const double PI = acos(-1.0);

void fft(vector<cd>& a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2.0 * PI / len * (invert ? -1.0 : 1.0);
        cd wlen(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len) {
            cd w(1.0);
            int half = len >> 1;
            for (int j = 0; j < half; j++) {
                cd u = a[i + j];
                cd v = a[i + j + half] * w;
                a[i + j] = u + v;
                a[i + j + half] = u - v;
                w *= wlen;
            }
        }
    }
    if (invert) {
        for (cd& x : a) x /= (double)n;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = (int)s.size();

    int sz = 1;
    while (sz < 2 * n) sz <<= 1;

    vector<cd> fa(sz, 0), fb(sz, 0);
    for (int i = 0; i < n; i++) {
        if (s[i] == '1') {
            fa[i] = 1.0;
            fb[n - 1 - i] = 1.0;
        }
    }

    fft(fa, false);
    fft(fb, false);
    for (int i = 0; i < sz; i++) fa[i] *= fb[i];
    fft(fa, true);

    for (int k = 1; k < n; k++) {
        cout << llround(fa[n - 1 + k].real()) << (k + 1 == n ? '\n' : ' ');
    }
    return 0;
}
