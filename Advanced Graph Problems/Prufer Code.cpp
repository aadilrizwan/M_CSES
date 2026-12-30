// Problem: Prüfer Code
// Problem Link: https://cses.fi/problemset/task/1134
// Approach: Linear-time decoding maintaining the smallest-label leaf pointer
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> code(n - 2);
    vector<int> deg(n + 1, 1);
    for (int i = 0; i < n - 2; i++) {
        cin >> code[i];
        deg[code[i]]++;
    }

    int ptr = 1;
    while (deg[ptr] != 1) ptr++;
    int leaf = ptr;

    for (int v : code) {
        cout << leaf << ' ' << v << '\n';
        deg[leaf]--;
        deg[v]--;
        if (deg[v] == 1 && v < ptr) {
            leaf = v;
        } else {
            ptr++;
            while (deg[ptr] != 1) ptr++;
            leaf = ptr;
        }
    }
    cout << leaf << ' ' << n << '\n';
    return 0;
}
