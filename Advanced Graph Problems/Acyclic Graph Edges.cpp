// Problem: Acyclic Graph Edges
// Problem Link: https://cses.fi/problemset/task/1756
// Approach: Orient every edge from the smaller node index to the larger node index
// TC: O(m)
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        if (a > b) swap(a, b);
        cout << a << ' ' << b << '\n';
    }
    return 0;
}
