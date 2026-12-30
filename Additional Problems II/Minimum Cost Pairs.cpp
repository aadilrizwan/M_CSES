// Problem: Minimum Cost Pairs
// Problem Link: https://cses.fi/problemset/task/3402
// Approach: Sort the array and reduce to picking k non-adjacent gaps; maintain gaps in a doubly linked list + ordered set and repeatedly contract the minimum gap via val[i] = val[l] + val[r] - val[i].
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> x(n);
    for (int i = 0; i < n; i++) cin >> x[i];
    sort(x.begin(), x.end());

    int m = n - 1;
    vector<long long> val(m);
    vector<int> L(m), R(m);
    set<pair<long long, int>> st;
    for (int i = 0; i < m; i++) {
        val[i] = x[i + 1] - x[i];
        L[i] = i - 1;
        R[i] = (i + 1 < m ? i + 1 : -1);
        st.insert({val[i], i});
    }

    int kmax = n / 2;
    long long ans = 0;
    for (int k = 1; k <= kmax; k++) {
        auto [d, i] = *st.begin();
        st.erase(st.begin());
        ans += d;
        if (k > 1) cout << ' ';
        cout << ans;

        int l = L[i], r = R[i];
        if (l == -1 && r == -1) continue;
        if (l == -1) {
            st.erase({val[r], r});
            int rr = R[r];
            if (rr != -1) L[rr] = -1;
        } else if (r == -1) {
            st.erase({val[l], l});
            int ll = L[l];
            if (ll != -1) R[ll] = -1;
        } else {
            st.erase({val[l], l});
            st.erase({val[r], r});
            val[i] = val[l] + val[r] - val[i];
            int ll = L[l], rr = R[r];
            L[i] = ll;
            R[i] = rr;
            if (ll != -1) R[ll] = i;
            if (rr != -1) L[rr] = i;
            st.insert({val[i], i});
        }
    }
    cout << '\n';
    return 0;
}
