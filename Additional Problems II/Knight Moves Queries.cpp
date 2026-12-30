// Problem: Knight Moves Queries
// Problem Link: https://cses.fi/problemset/task/3218
// Approach: Closed-form knight distance on the 1-indexed first quadrant with small corner exceptions (1,0), (1,1), (2,2) in 0-indexed coordinates.
// TC: O(n)
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    while (n--) {
        long long x, y;
        cin >> x >> y;
        long long dx = x - 1, dy = y - 1;
        if (dx < dy) swap(dx, dy);

        long long d;
        if (dx == 1 && dy == 0) {
            d = 3;
        } else if (dx == 1 && dy == 1) {
            d = 4;
        } else if (dx == 2 && dy == 2) {
            d = 4;
        } else {
            d = max((dx + 1) / 2, (dx + dy + 2) / 3);
            if ((d + dx + dy) & 1) d++;
        }
        cout << d << '\n';
    }
    return 0;
}
