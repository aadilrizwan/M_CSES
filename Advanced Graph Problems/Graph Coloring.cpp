// Problem: Graph Coloring
// Problem Link: https://cses.fi/problemset/task/3308
// Approach: SOS DP + inclusion-exclusion for exact chromatic number, reconstruct via maximal independent sets
// TC: O(n * 2^n + 3^(n/3) * 2^n)
// SC: O(2^n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> adj(n, 0);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        adj[a] |= (1 << b);
        adj[b] |= (1 << a);
    }

    if (m == 0) {
        cout << 1 << '\n';
        for (int i = 0; i < n; i++) cout << 1 << (i + 1 == n ? '\n' : ' ');
        return 0;
    }

    // Check bipartite (k = 2)
    vector<int> color(n, 0);
    bool bip = true;
    for (int i = 0; i < n && bip; i++) {
        if (color[i]) continue;
        queue<int> q;
        color[i] = 1;
        q.push(i);
        while (!q.empty() && bip) {
            int u = q.front();
            q.pop();
            for (int v = 0; v < n; v++) {
                if (!(adj[u] & (1 << v))) continue;
                if (!color[v]) {
                    color[v] = 3 - color[u];
                    q.push(v);
                } else if (color[v] == color[u]) {
                    bip = false;
                }
            }
        }
    }
    if (bip) {
        cout << 2 << '\n';
        for (int i = 0; i < n; i++) cout << color[i] << (i + 1 == n ? '\n' : ' ');
        return 0;
    }

    int N = 1 << n;
    vector<int> indepCnt(N, 0);
    vector<char> isIndep(N, 0);
    isIndep[0] = 1;
    indepCnt[0] = 1;
    for (int mask = 1; mask < N; mask++) {
        int v = __builtin_ctz(mask);
        int rest = mask ^ (1 << v);
        if (isIndep[rest] && !(adj[v] & rest)) {
            isIndep[mask] = 1;
            indepCnt[mask] = 1;
        }
    }
    for (int bit = 0; bit < n; bit++) {
        for (int mask = 0; mask < N; mask++) {
            if (mask & (1 << bit)) indepCnt[mask] += indepCnt[mask ^ (1 << bit)];
        }
    }

    static constexpr long long M1 = 1000000007LL;
    static constexpr long long M2 = 998244353LL;

    vector<long long> p1(N, 1), p2(N, 1);
    vector<int> parSign(N);
    for (int mask = 0; mask < N; mask++) {
        parSign[mask] = (__builtin_popcount(mask) & 1) ? -1 : 1;
    }

    int full = N - 1;
    auto modPow = [](long long base, int exp, long long mod) {
        long long res = 1;
        base %= mod;
        while (exp > 0) {
            if (exp & 1) res = res * base % mod;
            base = base * base % mod;
            exp >>= 1;
        }
        return res;
    };

    int k = 1;
    int fullParity = __builtin_popcount(full) & 1;
    for (k = 1; k <= n; k++) {
        long long s1 = 0, s2 = 0;
        for (int mask = 0; mask < N; mask++) {
            p1[mask] = p1[mask] * indepCnt[mask] % M1;
            p2[mask] = p2[mask] * indepCnt[mask] % M2;
            int sgn = ((__builtin_popcount(mask) & 1) == fullParity) ? 1 : -1;
            s1 += sgn * p1[mask];
            s2 += sgn * p2[mask];
        }
        s1 %= M1;
        s2 %= M2;
        if (k >= 3 && (s1 != 0 || s2 != 0)) break;
    }

    // Enumerate all maximal independent sets of the full graph (at most 324 for n = 16)
    vector<int> allMIS;
    auto bronKerbosch = [&](auto&& self, int R, int P, int X) -> void {
        if (P == 0 && X == 0) {
            allMIS.push_back(R);
            return;
        }
        int u = __builtin_ctz(P | X);
        int cand = P & (adj[u] | (1 << u)); // non-neighbors of u in complement = neighbors of u in graph
        while (cand) {
            int v = __builtin_ctz(cand);
            cand ^= (1 << v);
            int ban = adj[v] | (1 << v);
            self(self, R | (1 << v), P & ~ban, X & ~ban);
            P ^= (1 << v);
            X |= (1 << v);
        }
    };
    bronKerbosch(bronKerbosch, 0, full, 0);

    auto canColor = [&](int mask, int rem) {
        if (mask == 0) return true;
        if (rem == 0) return false;
        if (rem == 1) return isIndep[mask] != 0;
        int mp = __builtin_popcount(mask) & 1;
        long long s1 = 0, s2 = 0;
        for (int sub = mask; ; sub = (sub - 1) & mask) {
            int sgn = ((__builtin_popcount(sub) & 1) == mp) ? 1 : -1;
            long long c = indepCnt[sub];
            s1 += sgn * modPow(c, rem, M1);
            s2 += sgn * modPow(c, rem, M2);
            if (sub == 0) break;
        }
        return (s1 % M1 != 0) || (s2 % M2 != 0);
    };

    fill(color.begin(), color.end(), 0);
    int cur = full;
    for (int c = 1; c <= k; c++) {
        if (c == k) {
            for (int v = 0; v < n; v++) {
                if (cur & (1 << v)) color[v] = c;
            }
            break;
        }
        int firstV = __builtin_ctz(cur);
        unordered_set<int> tried;
        for (int mis : allMIS) {
            int s = mis & cur;
            if (!(s & (1 << firstV))) continue;
            if (!tried.insert(s).second) continue;
            if (canColor(cur ^ s, k - c)) {
                for (int v = 0; v < n; v++) {
                    if (s & (1 << v)) color[v] = c;
                }
                cur ^= s;
                break;
            }
        }
    }

    cout << k << '\n';
    for (int i = 0; i < n; i++) {
        cout << color[i] << (i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
