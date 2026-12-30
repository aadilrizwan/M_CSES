// Problem: Counting Rooms
// Problem Link: https://cses.fi/problemset/task/1192
// Approach: Iterative BFS flood-fill over '.' cells to count connected components.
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
    for (int i = 0; i < n; i++) cin >> g[i];
    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    int rooms = 0;
    queue<pair<int, int>> q;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (g[i][j] != '.') continue;
            rooms++;
            g[i][j] = '#';
            q.push({i, j});
            while (!q.empty()) {
                auto [r, c] = q.front(); q.pop();
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr >= 0 && nr < n && nc >= 0 && nc < m && g[nr][nc] == '.') {
                        g[nr][nc] = '#';
                        q.push({nr, nc});
                    }
                }
            }
        }
    }
    cout << rooms << "\n";
    return 0;
}
