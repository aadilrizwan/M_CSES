// Problem: Reversal Sorting
// Problem Link: https://cses.fi/problemset/task/2075
// Approach: Maintain the unsorted suffix in an implicit treap with lazy reversal and subtree minimum; repeatedly find the minimum, reverse it to the front, and pop it.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

mt19937 rng(712367821);

struct Node {
    int val, mn, sz, prio;
    bool rev;
    Node *l, *r;
    Node(int v) : val(v), mn(v), sz(1), prio((int)rng()), rev(false), l(nullptr), r(nullptr) {}
};

inline int get_sz(Node* t) { return t ? t->sz : 0; }
inline int get_mn(Node* t) { return t ? t->mn : INT_MAX; }

inline void push(Node* t) {
    if (t && t->rev) {
        t->rev = false;
        swap(t->l, t->r);
        if (t->l) t->l->rev ^= 1;
        if (t->r) t->r->rev ^= 1;
    }
}

inline void pull(Node* t) {
    if (t) {
        t->sz = 1 + get_sz(t->l) + get_sz(t->r);
        t->mn = min({t->val, get_mn(t->l), get_mn(t->r)});
    }
}

void split(Node* t, int k, Node*& a, Node*& b) {
    if (!t) {
        a = b = nullptr;
        return;
    }
    push(t);
    int lsz = get_sz(t->l);
    if (k <= lsz) {
        split(t->l, k, a, t->l);
        b = t;
    } else {
        split(t->r, k - lsz - 1, t->r, b);
        a = t;
    }
    pull(t);
}

Node* merge(Node* a, Node* b) {
    if (!a || !b) return a ? a : b;
    if (a->prio > b->prio) {
        push(a);
        a->r = merge(a->r, b);
        pull(a);
        return a;
    } else {
        push(b);
        b->l = merge(a, b->l);
        pull(b);
        return b;
    }
}

int find_min_pos(Node* t) {
    int target = t->mn;
    int pos = 0;
    while (t) {
        push(t);
        if (get_mn(t->l) == target) {
            t = t->l;
        } else if (t->val == target) {
            return pos + get_sz(t->l);
        } else {
            pos += get_sz(t->l) + 1;
            t = t->r;
        }
    }
    return pos;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    Node* root = nullptr;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        root = merge(root, new Node(x));
    }

    vector<pair<int, int>> ops;
    for (int i = 0; i < n; i++) {
        int pos = find_min_pos(root);
        if (pos > 0) {
            ops.push_back({i + 1, i + pos + 1});
            Node *a, *b;
            split(root, pos + 1, a, b);
            a->rev ^= 1;
            root = merge(a, b);
        }
        Node *first, *rest;
        split(root, 1, first, rest);
        root = rest;
    }

    cout << ops.size() << '\n';
    for (auto [a, b] : ops) cout << a << ' ' << b << '\n';
    return 0;
}
