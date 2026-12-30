// Problem: Stick Game
// Problem Link: https://cses.fi/problemset/task/1729
// Approach: Bottom-up DP marking position i as winning if any move leads to a losing state
// TC: O(n * k)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> moves(k);
    for (int i = 0; i < k; ++i) cin >> moves[i];
    sort(moves.begin(), moves.end());

    string out(n, 'L');
    vector<char> win(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        for (int p : moves) {
            if (p > i) break;
            if (!win[i - p]) {
                win[i] = 1;
                out[i - 1] = 'W';
                break;
            }
        }
    }

    cout << out << '\n';
    return 0;
}
