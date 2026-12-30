// Problem: Hidden Permutation
// Problem Link: https://cses.fi/problemset/task/3139
// Approach: Merge sort indices [1..n] using comparison queries (<= 8977 for n=1000).
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

static bool cmp_less(int i, int j) {
    cout << "? " << i << ' ' << j << endl;
    string res;
    if (!(cin >> res)) exit(0);
    return res == "YES";
}

static void merge_sort(vector<int>& ord, int l, int r, vector<int>& tmp) {
    if (r - l <= 1) return;
    int mid = (l + r) >> 1;
    merge_sort(ord, l, mid, tmp);
    merge_sort(ord, mid, r, tmp);
    int i = l, j = mid, k = l;
    while (i < mid && j < r) {
        if (cmp_less(ord[i], ord[j])) tmp[k++] = ord[i++];
        else tmp[k++] = ord[j++];
    }
    while (i < mid) tmp[k++] = ord[i++];
    while (j < r) tmp[k++] = ord[j++];
    for (int t = l; t < r; ++t) ord[t] = tmp[t];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> ord(n), tmp(n);
    iota(ord.begin(), ord.end(), 1);
    merge_sort(ord, 0, n, tmp);

    vector<int> ans(n + 1);
    for (int i = 0; i < n; ++i) ans[ord[i]] = i + 1;

    cout << '!';
    for (int i = 1; i <= n; ++i) cout << ' ' << ans[i];
    cout << endl;
    return 0;
}
