// Problem: String Transform
// Problem Link: https://cses.fi/problemset/task/1113
// Approach: Burrows-Wheeler Transform inversion using LF-mapping via counting sort
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string t;
    cin >> t;
    int n = (int)t.size();

    array<int, 27> cnt{};
    auto cid = [](char c) { return c == '#' ? 0 : (c - 'a' + 1); };
    for (char c : t) ++cnt[cid(c)];

    array<int, 27> start{};
    for (int i = 1; i < 27; ++i) start[i] = start[i - 1] + cnt[i - 1];

    vector<int> nxt(n);
    for (int i = 0; i < n; ++i) {
        nxt[start[cid(t[i])]++] = i;
    }

    string ans;
    ans.reserve(n - 1);
    int idx = nxt[0];
    for (int i = 0; i < n - 1; ++i) {
        idx = nxt[idx];
        ans.push_back(t[idx]);
    }

    cout << ans << '\n';
    return 0;
}
