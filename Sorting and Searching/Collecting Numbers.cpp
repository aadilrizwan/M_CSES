// Problem: Collecting Numbers
// Problem Link: https://cses.fi/problemset/task/2216
// Approach: Track position of each value; a new round starts whenever pos[v] < pos[v-1].
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    vector<int> pos(n + 1);
    for (int i = 1; i <= n; i++) {
        int x; cin >> x;
        pos[x] = i;
    }
    int rounds = 1;
    for (int v = 2; v <= n; v++) {
        if (pos[v] < pos[v - 1]) rounds++;
    }
    cout << rounds << "\n";
    return 0;
}
