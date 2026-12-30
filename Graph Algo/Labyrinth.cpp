// Problem: Labyrinth
// Problem Link: https://cses.fi/problemset/task/1193
// Approach: BFS from 'A' to 'B' storing parent move direction to reconstruct the shortest path.
// TC: O(n * m)
// SC: O(n * m)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    vector<string> g(n);
    pair<int, int> st, en;
    for (int i = 0; i < n; i++) {
        cin >> g[i];
        for (int j = 0; j < m; j++) {
            if (g[i][j] == 'A') st = {i, j};
            if (g[i][j] == 'B') en = {i, j};
        }
    }
    vector<vector<int>> par(n, vector<int>(m, -1));
    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    char dir[4] = {'U', 'D', 'L', 'R'};
    queue<pair<int, int>> q;
    q.push(st);
    par[st.first][st.second] = 4;
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        if (r == en.first && c == en.second) break;
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < n && nc >= 0 && nc < m && g[nr][nc] != '#' && par[nr][nc] == -1) {
                par[nr][nc] = d;
                q.push({nr, nc});
            }
        }
    }
    if (par[en.first][en.second] == -1) {
        cout << "NO\n";
        return 0;
    }
    string path;
    int r = en.first, c = en.second;
    while (r != st.first || c != st.second) {
        int d = par[r][c];
        path.push_back(dir[d]);
        r -= dr[d];
        c -= dc[d];
    }
    reverse(path.begin(), path.end());
    cout << "YES\n" << path.size() << "\n" << path << "\n";
    return 0;
}
