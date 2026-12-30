// Problem: Sliding Window Or
// Problem Link: https://cses.fi/problemset/task/3405
// Approach: Two-stack queue (SWAG) maintaining prefix/suffix bitwise OR in O(1) amortized per step.
// TC: O(n)
// SC: O(k)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    long long x, a, b, c;
    if (!(cin >> n >> k >> x >> a >> b >> c)) return 0;

    vector<int> front_or(k + 1), back_val(k + 1);
    int front_top = 0, back_top = 0;
    int back_or = 0;

    auto push = [&](int v) {
        back_val[++back_top] = v;
        back_or |= v;
    };

    auto pop = [&]() {
        if (front_top == 0) {
            while (back_top > 0) {
                int v = back_val[back_top--];
                front_or[front_top + 1] = (front_top == 0 ? v : (front_or[front_top] | v));
                ++front_top;
            }
            back_or = 0;
        }
        --front_top;
    };

    auto query = [&]() -> int {
        return (front_top ? front_or[front_top] : 0) | back_or;
    };

    long long cur = x;
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        push((int)cur);
        if (i >= k - 1) {
            ans ^= query();
            pop();
        }
        cur = (a * cur + b) % c;
    }

    cout << ans << '\n';
    return 0;
}
