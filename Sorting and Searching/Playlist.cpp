// Problem: Playlist
// Problem Link: https://cses.fi/problemset/task/1141
// Approach: Sliding window tracking the last seen position of each song using a map (avoids unordered_map hack).
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    map<int, int> last;
    int l = 0, ans = 0;
    for (int r = 0; r < n; r++) {
        int x; cin >> x;
        auto it = last.find(x);
        if (it != last.end() && it->second >= l) {
            l = it->second + 1;
        }
        last[x] = r;
        ans = max(ans, r - l + 1);
    }
    cout << ans << "\n";
    return 0;
}
