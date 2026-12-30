// Problem: Bit Inversions
// Problem Link: https://cses.fi/problemset/task/1188
// Approach: Maintain split positions between adjacent unequal bits in a set and all run lengths in a multiset. Each bit flip toggles at most two adjacent split positions.
// TC: O((n + m) log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = (int)s.size();

    set<int> cuts;
    multiset<int> lens;
    cuts.insert(0);
    cuts.insert(n);
    lens.insert(n);

    auto add_cut = [&](int p) {
        auto it = cuts.lower_bound(p);
        int r = *it;
        int l = *prev(it);
        lens.erase(lens.find(r - l));
        lens.insert(p - l);
        lens.insert(r - p);
        cuts.insert(p);
    };

    auto remove_cut = [&](int p) {
        auto it = cuts.find(p);
        int l = *prev(it);
        int r = *next(it);
        lens.erase(lens.find(p - l));
        lens.erase(lens.find(r - p));
        lens.insert(r - l);
        cuts.erase(it);
    };

    auto toggle_cut = [&](int p) {
        if (cuts.count(p)) remove_cut(p);
        else add_cut(p);
    };

    for (int i = 1; i < n; i++) {
        if (s[i] != s[i - 1]) add_cut(i);
    }

    int m;
    cin >> m;
    for (int i = 0; i < m; i++) {
        int x;
        cin >> x;
        x--;
        if (x > 0) toggle_cut(x);
        if (x + 1 < n) toggle_cut(x + 1);
        if (i) cout << ' ';
        cout << *lens.rbegin();
    }
    cout << '\n';
    return 0;
}
