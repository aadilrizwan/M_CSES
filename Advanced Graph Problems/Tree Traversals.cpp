// Problem: Tree Traversals
// Problem Link: https://cses.fi/problemset/task/1702
// Approach: Iterative reconstruction of postorder from preorder and inorder indices
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> pre(n), in(n), pos(n + 1);
    for (int i = 0; i < n; i++) cin >> pre[i];
    for (int i = 0; i < n; i++) {
        cin >> in[i];
        pos[in[i]] = i;
    }

    struct Frame {
        int preL, preR, inL, inR;
        bool expanded;
    };
    vector<Frame> st;
    st.reserve(n);
    st.push_back({0, n - 1, 0, n - 1, false});

    vector<int> post;
    post.reserve(n);
    while (!st.empty()) {
        Frame f = st.back();
        st.pop_back();
        if (f.preL > f.preR) continue;
        int root = pre[f.preL];
        if (f.expanded) {
            post.push_back(root);
            continue;
        }
        int mid = pos[root];
        int leftSize = mid - f.inL;
        st.push_back({f.preL, f.preR, f.inL, f.inR, true});
        st.push_back({f.preL + leftSize + 1, f.preR, mid + 1, f.inR, false});
        st.push_back({f.preL + 1, f.preL + leftSize, f.inL, mid - 1, false});
    }

    for (int i = 0; i < n; i++) {
        cout << post[i] << (i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
