// Problem: Collecting Numbers II
// Problem Link: https://cses.fi/problemset/task/2217
// Approach: Maintain inversion count of adjacent values (pos[v] > pos[v+1]) and update only affected pairs per swap.
// TC: O(n + m)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    vector<int> arr(n + 1), pos(n + 2, n + 1);
    pos[0] = 0;
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
        pos[arr[i]] = i;
    }
    int rounds = 1;
    for (int v = 1; v < n; v++) {
        if (pos[v] > pos[v + 1]) rounds++;
    }
    while (m--) {
        int a, b; cin >> a >> b;
        int x = arr[a], y = arr[b];
        // Collect unique adjacent value pairs affected by swapping x and y
        set<pair<int, int>> pairs;
        for (int v : {x, y}) {
            if (v > 1) pairs.insert({v - 1, v});
            if (v < n) pairs.insert({v, v + 1});
        }
        for (auto &[u, v] : pairs) rounds -= (pos[u] > pos[v]);
        swap(arr[a], arr[b]);
        pos[x] = b;
        pos[y] = a;
        for (auto &[u, v] : pairs) rounds += (pos[u] > pos[v]);
        cout << rounds << "\n";
    }
    return 0;
}
