// Problem: Inversion Probability
// Problem Link: https://cses.fi/problemset/task/1728
// Approach: Linearity of expectation with exact BigInt rational arithmetic and exact round half to even
// TC: O(n^2 + max_r^2)
// SC: O(max_r^2)

#include <bits/stdc++.h>
using namespace std;

struct BigInt {
    static const uint32_t BASE = 1'000'000'000;
    vector<uint32_t> d;

    BigInt(uint64_t v = 0) {
        while (v > 0) {
            d.push_back(uint32_t(v % BASE));
            v /= BASE;
        }
    }

    void trim() {
        while (!d.empty() && d.back() == 0) d.pop_back();
    }

    bool ge(const BigInt& o) const {
        if (d.size() != o.d.size()) return d.size() > o.d.size();
        for (int i = int(d.size()) - 1; i >= 0; --i) {
            if (d[i] != o.d[i]) return d[i] > o.d[i];
        }
        return true;
    }

    bool eq(const BigInt& o) const {
        return d == o.d;
    }

    void add(const BigInt& o) {
        size_t n = max(d.size(), o.d.size());
        d.resize(n, 0);
        uint64_t carry = 0;
        for (size_t i = 0; i < n || carry; ++i) {
            if (i == d.size()) d.push_back(0);
            uint64_t cur = carry + d[i] + (i < o.d.size() ? o.d[i] : 0);
            d[i] = uint32_t(cur % BASE);
            carry = cur / BASE;
        }
    }

    void sub(const BigInt& o) {
        int64_t borrow = 0;
        for (size_t i = 0; i < o.d.size() || borrow; ++i) {
            int64_t cur = int64_t(d[i]) - (i < o.d.size() ? int64_t(o.d[i]) : 0) - borrow;
            if (cur < 0) {
                cur += BASE;
                borrow = 1;
            } else {
                borrow = 0;
            }
            d[i] = uint32_t(cur);
        }
        trim();
    }

    void mul_small(uint64_t m) {
        if (m == 0 || d.empty()) {
            d.clear();
            return;
        }
        uint64_t carry = 0;
        for (size_t i = 0; i < d.size() || carry; ++i) {
            if (i == d.size()) d.push_back(0);
            uint64_t cur = carry + uint64_t(d[i]) * m;
            d[i] = uint32_t(cur % BASE);
            carry = cur / BASE;
        }
        trim();
    }

    BigInt div_small(uint64_t v) const {
        BigInt q;
        q.d.resize(d.size());
        uint64_t rem = 0;
        for (int i = int(d.size()) - 1; i >= 0; --i) {
            uint64_t cur = rem * BASE + d[i];
            q.d[i] = uint32_t(cur / v);
            rem = cur % v;
        }
        q.trim();
        return q;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> r(n);
    for (int i = 0; i < n; ++i) cin >> r[i];

    const int MAXD = 10000;
    vector<long long> cnt(MAXD + 1, 0);
    for (int a = 0; a < n; ++a) {
        for (int b = a + 1; b < n; ++b) {
            int ra = r[a], rb = r[b];
            int den = ra * rb;
            long long num;
            if (ra <= rb) {
                num = 1LL * ra * (ra - 1) / 2;
            } else {
                num = 1LL * rb * (2 * ra - rb - 1) / 2;
            }
            cnt[den] += num;
        }
    }

    long long int_part = 0;
    vector<pair<long long, int>> fracs;
    vector<int> max_exp(101, 0);

    for (int d = 1; d <= MAXD; ++d) {
        if (cnt[d] == 0) continue;
        int_part += cnt[d] / d;
        long long num = cnt[d] % d;
        if (num == 0) continue;
        long long g = std::gcd(num, (long long)d);
        num /= g;
        int dr = d / int(g);
        fracs.push_back({num, dr});

        int tmp = dr;
        for (int p = 2; p * p <= tmp; ++p) {
            if (tmp % p == 0) {
                int e = 0;
                while (tmp % p == 0) {
                    tmp /= p;
                    ++e;
                }
                if (e > max_exp[p]) max_exp[p] = e;
            }
        }
        if (tmp > 1 && max_exp[tmp] < 1) max_exp[tmp] = 1;
    }

    BigInt L(1);
    for (int p = 2; p <= 100; ++p) {
        for (int e = 0; e < max_exp[p]; ++e) {
            L.mul_small(p);
        }
    }

    BigInt rem(0);
    for (auto [num, dr] : fracs) {
        BigInt term = L.div_small(dr);
        term.mul_small(num);
        rem.add(term);
        while (rem.ge(L)) {
            rem.sub(L);
            ++int_part;
        }
    }

    int dig[6];
    for (int i = 0; i < 6; ++i) {
        rem.mul_small(10);
        int dg = 0;
        while (rem.ge(L)) {
            rem.sub(L);
            ++dg;
        }
        dig[i] = dg;
    }

    rem.mul_small(2);
    bool round_up = false;
    if (rem.ge(L)) {
        if (!rem.eq(L) || (dig[5] & 1)) round_up = true;
    }

    if (round_up) {
        int carry = 1;
        for (int i = 5; i >= 0 && carry; --i) {
            dig[i] += carry;
            if (dig[i] == 10) {
                dig[i] = 0;
                carry = 1;
            } else {
                carry = 0;
            }
        }
        if (carry) ++int_part;
    }

    cout << int_part << '.';
    for (int i = 0; i < 6; ++i) cout << dig[i];
    cout << '\n';
    return 0;
}
