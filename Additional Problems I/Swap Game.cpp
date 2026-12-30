// Problem: Swap Game
// Problem Link: https://cses.fi/problemset/task/1670
// Approach: Bidirectional BFS over the 9! permutation space encoded via Lehmer code (factoradic rank) using adjacent horizontal/vertical swaps.
// TC: O(9! * 12) worst case, much faster in practice with bidirectional BFS
// SC: O(9!)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    static constexpr int N = 9;
    static constexpr int TOTAL = 362880;
    static constexpr int fact[9] = {1, 1, 2, 6, 24, 120, 720, 5040, 40320};
    static constexpr int swaps[12][2] = {
        {0, 1}, {1, 2}, {3, 4}, {4, 5}, {6, 7}, {7, 8},
        {0, 3}, {1, 4}, {2, 5}, {3, 6}, {4, 7}, {5, 8}
    };

    auto encode = [&](const array<int, 9>& a) {
        int rank = 0, mask = 0;
        for (int i = 0; i < N; i++) {
            int v = a[i];
            int smaller = v - __builtin_popcount(mask & ((1 << v) - 1));
            rank += smaller * fact[8 - i];
            mask |= (1 << v);
        }
        return rank;
    };

    auto decode = [&](int rank) {
        array<int, 9> a;
        int avail = (1 << 9) - 1;
        for (int i = 0; i < N; i++) {
            int f = fact[8 - i];
            int idx = rank / f;
            rank %= f;
            int cnt = 0;
            for (int v = 0; v < 9; v++) {
                if (avail & (1 << v)) {
                    if (cnt == idx) {
                        a[i] = v;
                        avail ^= (1 << v);
                        break;
                    }
                    cnt++;
                }
            }
        }
        return a;
    };

    array<int, 9> start_arr, goal_arr;
    for (int i = 0; i < 9; i++) {
        cin >> start_arr[i];
        start_arr[i]--;
        goal_arr[i] = i;
    }

    int s = encode(start_arr);
    int g = encode(goal_arr);
    if (s == g) {
        cout << 0 << '\n';
        return 0;
    }

    vector<int8_t> dist(TOTAL, 0);
    queue<int> qs, qg;
    dist[s] = 1;
    dist[g] = -1;
    qs.push(s);
    qg.push(g);

    while (!qs.empty() && !qg.empty()) {
        bool expand_s = (qs.size() <= qg.size());
        queue<int>& q = expand_s ? qs : qg;
        int sz = (int)q.size();
        while (sz--) {
            int u = q.front();
            q.pop();
            int du = dist[u];
            array<int, 9> a = decode(u);
            for (auto [i, j] : swaps) {
                swap(a[i], a[j]);
                int v = encode(a);
                swap(a[i], a[j]);
                if (dist[v] == 0) {
                    dist[v] = (int8_t)(expand_s ? du + 1 : du - 1);
                    q.push(v);
                } else if ((expand_s && dist[v] < 0) || (!expand_s && dist[v] > 0)) {
                    int ans = abs(du) + abs(dist[v]) - 1;
                    cout << ans << '\n';
                    return 0;
                }
            }
        }
    }

    return 0;
}
