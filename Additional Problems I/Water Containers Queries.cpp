// Problem: Water Containers Queries
// Problem Link: https://cses.fi/problemset/task/3214
// Approach: By Bezout's identity, measuring x units in container A is possible iff x <= a and gcd(a, b) divides x.
// TC: O(n log(min(a, b)))
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    while (n--) {
        long long a, b, x;
        cin >> a >> b >> x;
        if (x <= a && x % gcd(a, b) == 0) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    return 0;
}
