// Problem: Substring Reversals
// Problem Link: https://cses.fi/problemset/task/2073
// Approach: Implicit treap with lazy reversal flag; each reversal splits out [a, b], toggles rev, and merges back.
// TC: O((n + m) log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct Node {
    char ch;
    bool rev;
    uint32_t prio;
    int sz;
    int l, r;
};

static constexpr int MAXN = 200005;
static Node tr[MAXN];
static int nodes = 0;

inline int sz(int t) { return t ? tr[t].sz : 0; }
inline void pull(int t) { tr[t].sz = 1 + sz(tr[t].l) + sz(tr[t].r); }

inline void push(int t) {
    if (t && tr[t].rev) {
        tr[t].rev = false;
        swap(tr[t].l, tr[t].r);
        if (tr[t].l) tr[tr[t].l].rev ^= 1;
        if (tr[t].r) tr[tr[t].r].rev ^= 1;
    }
}

int merge(int a, int b) {
    if (!a || !b) return a ? a : b;
    if (tr[a].prio > tr[b].prio) {
        push(a);
        tr[a].r = merge(tr[a].r, b);
        pull(a);
        return a;
    } else {
        push(b);
        tr[b].l = merge(a, tr[b].l);
        pull(b);
        return b;
    }
}

void split(int t, int k, int& a, int& b) {
    if (!t) {
        a = b = 0;
        return;
    }
    push(t);
    if (sz(tr[t].l) < k) {
        split(tr[t].r, k - sz(tr[t].l) - 1, tr[t].r, b);
        a = t;
    } else {
        split(tr[t].l, k, a, tr[t].l);
        b = t;
    }
    pull(t);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    string s;
    cin >> s;

    mt19937 rng(712367821);
    int root = 0;
    for (int i = 0; i < n; i++) {
        int id = ++nodes;
        tr[id] = {s[i], false, rng(), 1, 0, 0};
        root = merge(root, id);
    }

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        int t1, t2, t3;
        split(root, b, t1, t3);
        split(t1, a - 1, t1, t2);
        if (t2) tr[t2].rev ^= 1;
        root = merge(merge(t1, t2), t3);
    }

    string out;
    out.reserve(n);
    vector<int> st;
    int cur = root;
    while (cur || !st.empty()) {
        while (cur) {
            push(cur);
            st.push_back(cur);
            cur = tr[cur].l;
        }
        cur = st.back();
        st.pop_back();
        out.push_back(tr[cur].ch);
        cur = tr[cur].r;
    }

    cout << out << '\n';
    return 0;
}
