// Problem: Traffic Lights
// Problem Link: https://cses.fi/problemset/task/1163
// Approach: Maintain sorted light positions in a set and passage lengths in a multiset; split one segment per insertion.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int x, n; cin >> x >> n;
    set<int> lights = {0, x};
    multiset<int> lens = {x};
    for (int i = 0; i < n; i++) {
        int p; cin >> p;
        auto it = lights.upper_bound(p);
        int r = *it;
        int l = *prev(it);
        lens.erase(lens.find(r - l));
        lens.insert(p - l);
        lens.insert(r - p);
        lights.insert(p);
        cout << *lens.rbegin() << (i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
