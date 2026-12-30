// Problem: Sum of Four Values
// Problem Link: https://cses.fi/problemset/task/1642
// Approach: Meet-in-the-middle with pair sums; sweep i from left to right inserting pairs ending before i so indices never overlap.
// TC: O(n^2) expected (worst-case O(n^2 log n) with map, or hash table with splitmix64)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

struct SplitMixHash {
    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED = chrono::steady_clock::now().time_since_epoch().count();
        x += FIXED + 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; ll x; cin >> n >> x;
    vector<ll> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    unordered_map<ll, pair<int, int>, SplitMixHash> seen;
    seen.reserve(n * n / 2 + 10);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            auto it = seen.find(x - a[i] - a[j]);
            if (it != seen.end()) {
                cout << it->second.first + 1 << " " << it->second.second + 1 << " "
                     << i + 1 << " " << j + 1 << "\n";
                return 0;
            }
        }
        // Only insert pairs (p, i) with p < i so future (i', j') have p < i < i' < j'
        for (int p = 0; p < i; p++) {
            seen[a[p] + a[i]] = {p, i};
        }
    }
    cout << "IMPOSSIBLE\n";
    return 0;
}
