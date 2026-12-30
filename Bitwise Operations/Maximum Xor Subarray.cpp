// Problem: Maximum Xor Subarray
// Problem Link: https://cses.fi/problemset/task/1655
// Approach: Insert prefix XORs into a flat binary trie and greedily query opposite bits.
// TC: O(n log V)
// SC: O(n log V)

#include <bits/stdc++.h>
using namespace std;

const int MAXB = 30;
const int MAXN = 200005;
int nxt[MAXN * MAXB + 5][2];
int nodes = 1;

void insert_val(int x) {
    int u = 0;
    for (int b = MAXB - 1; b >= 0; --b) {
        int bit = (x >> b) & 1;
        if (!nxt[u][bit]) nxt[u][bit] = nodes++;
        u = nxt[u][bit];
    }
}

int query_max(int x) {
    int u = 0, res = 0;
    for (int b = MAXB - 1; b >= 0; --b) {
        int bit = (x >> b) & 1;
        if (nxt[u][bit ^ 1]) {
            res |= (1 << b);
            u = nxt[u][bit ^ 1];
        } else {
            u = nxt[u][bit];
        }
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    insert_val(0);
    int pref = 0, ans = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        pref ^= x;
        ans = max(ans, query_max(pref));
        insert_val(pref);
    }

    cout << ans << '\n';
    return 0;
}
