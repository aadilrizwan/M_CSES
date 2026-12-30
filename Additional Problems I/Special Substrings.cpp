// Problem: Special Substrings
// Problem Link: https://cses.fi/problemset/task/2186
// Approach: A substring has equal counts for all k distinct characters in the string iff the prefix frequency vectors differ by a constant offset; normalize each prefix by subtracting the first character's count, sort, and sum C(freq, 2).
// TC: O(n * k * log n)
// SC: O(n * 26)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = (int)s.size();

    array<int, 26> id;
    id.fill(-1);
    int k = 0;
    for (char c : s) {
        if (id[c - 'a'] == -1) id[c - 'a'] = k++;
    }

    if (k == 1) {
        cout << 1LL * n * (n + 1) / 2 << '\n';
        return 0;
    }

    vector<array<int, 26>> states;
    states.reserve(n + 1);
    array<int, 26> cnt{};
    states.push_back(array<int, 26>{});

    for (char c : s) {
        cnt[id[c - 'a']]++;
        array<int, 26> norm{};
        int base = cnt[0];
        for (int i = 1; i < k; i++) norm[i - 1] = cnt[i] - base;
        states.push_back(norm);
    }

    sort(states.begin(), states.end());
    long long ans = 0;
    long long run = 1;
    for (size_t i = 1; i < states.size(); i++) {
        if (states[i] == states[i - 1]) {
            run++;
        } else {
            ans += run * (run - 1) / 2;
            run = 1;
        }
    }
    ans += run * (run - 1) / 2;

    cout << ans << '\n';
    return 0;
}
