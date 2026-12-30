// Problem: Beautiful Permutation II
// Problem Link: https://cses.fi/problemset/task/3175
// Approach: For n >= 9, greedily emit (1, 3, 5, 2, 4) and shift by +5 (since the remaining >= 4 elements always have a solution starting with >= 6). Finish base cases n in {1, 4, 5, 6, 7, 8} directly; n in {2, 3} have no solution.
// TC: O(n)
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    if (n == 2 || n == 3) {
        cout << "NO SOLUTION\n";
        return 0;
    }

    bool first = true;
    auto emit = [&](int x) {
        if (!first) cout << ' ';
        first = false;
        cout << x;
    };

    int off = 0;
    while (n - off >= 9) {
        for (int x : {1, 3, 5, 2, 4}) emit(off + x);
        off += 5;
    }

    int rem = n - off;
    if (rem == 1) {
        emit(off + 1);
    } else if (rem == 4) {
        for (int x : {2, 4, 1, 3}) emit(off + x);
    } else if (rem == 5) {
        for (int x : {1, 3, 5, 2, 4}) emit(off + x);
    } else if (rem == 6) {
        for (int x : {1, 3, 5, 2, 4, 6}) emit(off + x);
    } else if (rem == 7) {
        for (int x : {1, 3, 5, 2, 6, 4, 7}) emit(off + x);
    } else if (rem == 8) {
        for (int x : {1, 3, 5, 2, 6, 8, 4, 7}) emit(off + x);
    }

    cout << '\n';
    return 0;
}
