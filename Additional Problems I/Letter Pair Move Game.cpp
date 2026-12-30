// Problem: Letter Pair Move Game
// Problem Link: https://cses.fi/problemset/task/2427
// Approach: For n <= 4, solve optimally via BFS. For n >= 5, greedily place A's from the left until n - 4 remain and B's from the right until an 8-box middle window remains (at most 3 moves each), then finish the 8-box window with BFS.
// TC: O(n^2) + constant BFS on at most 560 states
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

static bool is_goal(const string& s) {
    bool seen_b = false;
    for (char c : s) {
        if (c == 'B') seen_b = true;
        else if (c == 'A' && seen_b) return false;
    }
    return true;
}

static pair<bool, vector<string>> bfs_solve(const string& start) {
    if (is_goal(start)) return {true, {}};
    int len = (int)start.size();
    unordered_map<string, pair<string, string>> parent;
    queue<string> q;
    q.push(start);
    parent[start] = {"", ""};

    string found;
    while (!q.empty()) {
        string u = q.front();
        q.pop();
        int e = (int)u.find('.');
        for (int i = 0; i + 1 < len; i++) {
            if (u[i] == '.' || u[i + 1] == '.') continue;
            string v = u;
            swap(v[i], v[e]);
            swap(v[i + 1], v[e + 1]);
            if (parent.count(v)) continue;
            parent[v] = {u, v};
            if (is_goal(v)) {
                found = v;
                break;
            }
            q.push(v);
        }
        if (!found.empty()) break;
    }

    if (found.empty()) return {false, {}};
    vector<string> moves;
    for (string cur = found; cur != start; cur = parent[cur].first) {
        moves.push_back(cur);
    }
    reverse(moves.begin(), moves.end());
    return {true, moves};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;
    cin >> n >> s;

    if (n <= 4) {
        auto [ok, moves] = bfs_solve(s);
        if (!ok) {
            cout << -1 << '\n';
        } else {
            cout << moves.size() << '\n';
            for (const auto& m : moves) cout << m << '\n';
        }
        return 0;
    }

    vector<string> moves;
    int e = (int)s.find('.');
    auto do_move = [&](int idx) {
        swap(s[idx], s[e]);
        swap(s[idx + 1], s[e + 1]);
        e = idx;
        moves.push_back(s);
    };

    // Place A's at positions 0 .. n - 5
    int l = 0, r = 2 * n - 1;
    while (l < n - 4) {
        if (s[l] == 'A') {
            l++;
            continue;
        }
        if (e != l) {
            if (e == l + 1) do_move(r - 1);
            do_move(l);
        }
        int j = l + 2;
        while (j < r && s[j] != 'A') j++;
        do_move(j);
        l++;
    }

    // Place B's from the right until window [l, r] has size 8
    while (r - l + 1 > 8) {
        if (s[r] == 'B') {
            r--;
            continue;
        }
        if (e != r - 1) {
            if (e == r - 2) do_move(l);
            do_move(r - 1);
        }
        int j = r - 2;
        while (j > l && s[j] != 'B') j--;
        do_move(j - 1);
        r--;
    }

    string mid = s.substr(l, r - l + 1);
    auto [ok, mid_moves] = bfs_solve(mid);
    if (!ok) {
        cout << -1 << '\n';
        return 0;
    }

    string pref = s.substr(0, l);
    string suf = s.substr(r + 1);
    for (const auto& m : mid_moves) {
        moves.push_back(pref + m + suf);
    }

    cout << moves.size() << '\n';
    for (const auto& m : moves) cout << m << '\n';
    return 0;
}
