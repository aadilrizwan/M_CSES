// Problem: De Bruijn Sequence
// Problem Link: https://cses.fi/problemset/task/1692
// Approach: Eulerian circuit on the binary De Bruijn graph with 2^(n-1) nodes and 2^n edges using Hierholzer's algorithm.
// TC: O(2^n)
// SC: O(2^n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    if (n == 1) {
        cout << "01\n";
        return 0;
    }
    int nodes = 1 << (n - 1);
    int mask = nodes - 1;
    vector<int> ptr(nodes, 0);
    vector<pair<int, int>> st = {{0, -1}};
    string bits;
    while (!st.empty()) {
        int u = st.back().first;
        if (ptr[u] < 2) {
            int b = ptr[u]++;
            int v = ((u << 1) & mask) | b;
            st.push_back({v, b});
        } else {
            int b = st.back().second;
            st.pop_back();
            if (b != -1) bits.push_back((char)('0' + b));
        }
    }
    reverse(bits.begin(), bits.end());
    cout << string(n - 1, '0') << bits << "\n";
    return 0;
}
