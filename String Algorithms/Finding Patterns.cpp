// Problem: Finding Patterns
// Problem Link: https://cses.fi/problemset/task/2102
// Approach: Aho-Corasick automaton with reverse BFS failure-link propagation
// TC: O(|t| + sum(|p|) * 26)
// SC: O(sum(|p|) * 26)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string t;
    int k;
    cin >> t >> k;

    vector<array<int, 26>> nxt(1);
    nxt[0].fill(0);
    vector<int> fail(1, 0);
    vector<int> end_node(k);

    for (int i = 0; i < k; ++i) {
        string p;
        cin >> p;
        int u = 0;
        for (char ch : p) {
            int c = ch - 'a';
            if (!nxt[u][c]) {
                nxt[u][c] = (int)nxt.size();
                nxt.emplace_back();
                nxt.back().fill(0);
                fail.push_back(0);
            }
            u = nxt[u][c];
        }
        end_node[i] = u;
    }

    vector<int> order;
    order.reserve(nxt.size());
    queue<int> q;
    for (int c = 0; c < 26; ++c) {
        if (nxt[0][c]) {
            q.push(nxt[0][c]);
            order.push_back(nxt[0][c]);
        }
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int c = 0; c < 26; ++c) {
            int v = nxt[u][c];
            if (v) {
                fail[v] = nxt[fail[u]][c];
                q.push(v);
                order.push_back(v);
            } else {
                nxt[u][c] = nxt[fail[u]][c];
            }
        }
    }

    vector<char> vis(nxt.size(), 0);
    int u = 0;
    for (char ch : t) {
        u = nxt[u][ch - 'a'];
        vis[u] = 1;
    }
    for (int i = (int)order.size() - 1; i >= 0; --i) {
        int node = order[i];
        if (vis[node]) vis[fail[node]] = 1;
    }

    for (int i = 0; i < k; ++i) {
        cout << (vis[end_node[i]] ? "YES\n" : "NO\n");
    }
    return 0;
}
