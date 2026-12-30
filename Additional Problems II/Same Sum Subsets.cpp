// Problem: Same Sum Subsets
// Problem Link: https://cses.fi/problemset/task/3425
// Approach: Shrink to the smallest prefix guaranteed to collide by pigeonhole, build sorted meet-in-the-middle sum arrays, binary search a colliding sum via two pointers, and remove common elements.
// TC: O(n * 2^(n/2))
// SC: O(2^(n/2))

#include <bits/stdc++.h>
using namespace std;

vector<long long> build_sorted_sums(const vector<long long>& a) {
    vector<long long> sums = {0};
    for (long long x : a) {
        int sz = (int)sums.size();
        vector<long long> nxt(sz * 2);
        int i = 0, j = 0, k = 0;
        while (i < sz && j < sz) {
            long long v = sums[j] + x;
            if (sums[i] <= v) nxt[k++] = sums[i++];
            else nxt[k++] = v, j++;
        }
        while (i < sz) nxt[k++] = sums[i++];
        while (j < sz) nxt[k++] = sums[j++] + x;
        sums.swap(nxt);
    }
    return sums;
}

vector<uint32_t> find_masks(const vector<long long>& a, long long target, int need) {
    int n = (int)a.size();
    vector<uint32_t> res;
    int total = 1 << n;
    vector<long long> sum(total, 0);
    if (target == 0) {
        res.push_back(0);
        if ((int)res.size() == need) return res;
    }
    for (int mask = 1; mask < total; mask++) {
        int lsb = __builtin_ctz(mask);
        sum[mask] = sum[mask ^ (1 << lsb)] + a[lsb];
        if (sum[mask] == target) {
            res.push_back((uint32_t)mask);
            if ((int)res.size() == need) return res;
        }
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> x(n);
    for (int i = 0; i < n; i++) cin >> x[i];
    sort(x.begin(), x.end());

    // Quick duplicate check
    for (int i = 0; i + 1 < n; i++) {
        if (x[i] == x[i + 1]) {
            cout << "1\n" << x[i] << "\n1\n" << x[i + 1] << "\n";
            return 0;
        }
    }

    // Shrink to smallest prefix guaranteed to have a collision by pigeonhole
    long long pref = 0;
    for (int i = 0; i < n; i++) {
        pref += x[i];
        int m = i + 1;
        if (m < 62 && pref <= (1LL << m) - 2) {
            n = m;
            x.resize(n);
            break;
        }
    }

    int n1 = n / 2;
    vector<long long> a(x.begin(), x.begin() + n1);
    vector<long long> b(x.begin() + n1, x.end());

    vector<long long> L = build_sorted_sums(a);
    vector<long long> R = build_sorted_sums(b);
    int sL = (int)L.size(), sR = (int)R.size();

    auto count_le = [&](long long lim) {
        long long cnt = 0;
        int j = sR - 1;
        for (int i = 0; i < sL; i++) {
            while (j >= 0 && L[i] + R[j] > lim) j--;
            if (j < 0) break;
            cnt += j + 1;
        }
        return cnt;
    };

    long long total_sum = pref;
    long long lo = 0, hi = total_sum;
    long long cnt_below = 0;
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        long long c = count_le(mid);
        if (c - cnt_below > mid - lo + 1) {
            hi = mid;
        } else {
            cnt_below = c;
            lo = mid + 1;
        }
    }
    long long target = lo;

    // Find two distinct index pairs (i1, j1) != (i2, j2) with L[i] + R[j] == target
    vector<pair<long long, long long>> pairs;
    int j = sR - 1;
    for (int i = 0; i < sL && (int)pairs.size() < 2; i++) {
        while (j >= 0 && L[i] + R[j] > target) j--;
        if (j < 0) break;
        if (L[i] + R[j] == target) {
            int jj = j;
            while (jj >= 0 && L[i] + R[jj] == target && (int)pairs.size() < 2) {
                pairs.push_back({L[i], R[jj]});
                jj--;
            }
        }
    }

    if ((int)pairs.size() < 2) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    long long s1L = pairs[0].first, s1R = pairs[0].second;
    long long s2L = pairs[1].first, s2R = pairs[1].second;

    vector<uint32_t> mL1 = find_masks(a, s1L, (s1L == s2L ? 2 : 1));
    vector<uint32_t> mR1 = find_masks(b, s1R, (s1R == s2R ? 2 : 1));

    unsigned long long mask1 = (unsigned long long)mL1[0] | ((unsigned long long)mR1[0] << n1);
    unsigned long long mask2;
    if (s1L == s2L && s1R == s2R) {
        // Need two distinct combined masks
        if (mL1.size() >= 2) {
            mask2 = (unsigned long long)mL1[1] | ((unsigned long long)mR1[0] << n1);
        } else {
            mask2 = (unsigned long long)mL1[0] | ((unsigned long long)mR1[1] << n1);
        }
    } else if (s1L == s2L) {
        auto mR2 = find_masks(b, s2R, 1);
        mask2 = (unsigned long long)mL1[0] | ((unsigned long long)mR2[0] << n1);
    } else if (s1R == s2R) {
        auto mL2 = find_masks(a, s2L, 1);
        mask2 = (unsigned long long)mL2[0] | ((unsigned long long)mR1[0] << n1);
    } else {
        auto mL2 = find_masks(a, s2L, 1);
        auto mR2 = find_masks(b, s2R, 1);
        mask2 = (unsigned long long)mL2[0] | ((unsigned long long)mR2[0] << n1);
    }

    unsigned long long common = mask1 & mask2;
    mask1 ^= common;
    mask2 ^= common;

    vector<long long> A, B;
    for (int i = 0; i < n; i++) {
        if ((mask1 >> i) & 1) A.push_back(x[i]);
        if ((mask2 >> i) & 1) B.push_back(x[i]);
    }

    cout << A.size() << '\n';
    for (int i = 0; i < (int)A.size(); i++) {
        if (i) cout << ' ';
        cout << A[i];
    }
    cout << '\n' << B.size() << '\n';
    for (int i = 0; i < (int)B.size(); i++) {
        if (i) cout << ' ';
        cout << B[i];
    }
    cout << '\n';
    return 0;
}
