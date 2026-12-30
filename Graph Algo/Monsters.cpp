// Problem: Monsters
// Problem Link: https://cses.fi/problemset/task/1194
// Approach: Multi-source BFS from all monsters for arrival times, then BFS from player moving only to strictly earlier cells until reaching the boundary.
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
    const int INF = 1e9;
    vector<vector<int>> mdist(n, vector<int>(m, INF)), pdist(n, vector<int>(m, INF));
    vector<vector<int>> par(n, vector<int>(m, -1));
    queue<pair<int, int>> q;
    pair<int, int> st;
    for (int i = 0; i < n; i++) {
        cin >> g[i];
        for (int j = 0; j < m; j++) {
            if (g[i][j] == 'M') {
                mdist[i][j] = 0;
                q.push({i, j});
            } else if (g[i][j] == 'A') {
                st = {i, j};
            }
        }
    }
    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    char dir[4] = {'U', 'D', 'L', 'R'};
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < n && nc >= 0 && nc < m && g[nr][nc] != '#' && mdist[nr][nc] == INF) {
                mdist[nr][nc] = mdist[r][c] + 1;
                q.push({nr, nc});
            }
        }
    }
    pdist[st.first][st.second] = 0;
    q.push(st);
    pair<int, int> exitCell = {-1, -1};
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        if (r == 0 || r == n - 1 || c == 0 || c == m - 1) {
            exitCell = {r, c};
            break;
        }
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < n && nc >= 0 && nc < m && g[nr][nc] != '#' &&
                pdist[nr][nc] == INF && pdist[r][c] + 1 < mdist[nr][nc]) {
                pdist[nr][nc] = pdist[r][c] + 1;
                par[nr][nc] = d;
                q.push({nr, nc});
            }
        }
    }
    if (exitCell.first == -1) {
        cout << "NO\n";
        return 0;
    }
    string path;
    auto [r, c] = exitCell;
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
