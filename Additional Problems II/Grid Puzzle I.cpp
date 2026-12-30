// Problem: Grid Puzzle I
// Problem Link: https://cses.fi/problemset/task/2432
// Approach: Gale-Ryser greedy: for each row i, pick the a_i columns with the largest remaining capacities and decrement them.
// TC: O(n^2 log n)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n), b(n);
    int sumA = 0, sumB = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        sumA += a[i];
    }
    for (int j = 0; j < n; j++) {
        cin >> b[j];
        sumB += b[j];
    }
    if (sumA != sumB) {
        cout << -1 << '\n';
        return 0;
    }

    vector<string> g(n, string(n, '.'));
    vector<int> cols(n);
    iota(cols.begin(), cols.end(), 0);
    for (int i = 0; i < n; i++) {
        sort(cols.begin(), cols.end(), [&](int x, int y) {
            return b[x] > b[y];
        });
        for (int k = 0; k < a[i]; k++) {
            int j = cols[k];
            if (b[j] == 0) {
                cout << -1 << '\n';
                return 0;
            }
            b[j]--;
            g[i][j] = 'X';
        }
    }

    for (int i = 0; i < n; i++) cout << g[i] << '\n';
    return 0;
}
