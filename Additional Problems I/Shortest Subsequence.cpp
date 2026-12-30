// Problem: Shortest Subsequence
// Problem Link: https://cses.fi/problemset/task/1087
// Approach: Greedily partition the string into minimal blocks containing all four DNA characters (A, C, G, T); take the last character of each complete block plus any character missing from the final incomplete block.
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    string ans;
    int mask = 0;
    auto bit = [](char c) {
        if (c == 'A') return 0;
        if (c == 'C') return 1;
        if (c == 'G') return 2;
        return 3;
    };
    const char chars[] = "ACGT";

    for (char c : s) {
        mask |= 1 << bit(c);
        if (mask == 15) {
            ans.push_back(c);
            mask = 0;
        }
    }
    for (int i = 0; i < 4; i++) {
        if (!(mask & (1 << i))) {
            ans.push_back(chars[i]);
            break;
        }
    }

    cout << ans << '\n';
    return 0;
}
