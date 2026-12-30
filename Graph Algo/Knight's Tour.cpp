// Problem: Knight's Tour
// Problem Link: https://cses.fi/problemset/task/1689
// Approach: Backtracking DFS with Warnsdorff's heuristic (visit neighbor with fewest onward moves first).
// TC: Near O(1) for 8x8 board with Warnsdorff pruning
// SC: O(64)

#include <bits/stdc++.h>
using namespace std;

int board[8][8];
int dr[8] = {-2, -2, -1, -1, 1, 1, 2, 2};
int dc[8] = {-1, 1, -2, 2, -2, 2, -1, 1};

bool valid(int r, int c) {
    return r >= 0 && r < 8 && c >= 0 && c < 8 && board[r][c] == 0;
}

int degree(int r, int c) {
    int cnt = 0;
    for (int d = 0; d < 8; d++) if (valid(r + dr[d], c + dc[d])) cnt++;
    return cnt;
}

bool dfs(int r, int c, int step) {
    board[r][c] = step;
    if (step == 64) return true;
    vector<tuple<int, int, int>> moves;
    for (int d = 0; d < 8; d++) {
        int nr = r + dr[d], nc = c + dc[d];
        if (valid(nr, nc)) moves.push_back({degree(nr, nc), nr, nc});
    }
    sort(moves.begin(), moves.end());
    for (auto &[deg, nr, nc] : moves) {
        if (dfs(nr, nc, step + 1)) return true;
    }
    board[r][c] = 0;
    return false;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int x, y; cin >> x >> y; // x = column, y = row (1-indexed)
    dfs(y - 1, x - 1, 1);
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            cout << board[r][c] << (c == 7 ? '\n' : ' ');
        }
    }
    return 0;
}
