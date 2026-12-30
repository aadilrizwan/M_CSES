// Problem: Bracket Sequences II
// Problem Link: https://cses.fi/problemset/task/2187
// Approach: Reflection principle (ballot formula). Given prefix with balance k and remaining length rem = n - |s|, count paths staying >= 0.
// TC: O(n + log mod)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;
#define VLL vector<long long>
#define ll long long
const int mod = 1e9 + 7;
ll exp(ll base, ll pow){
    ll ans = 1%mod;
    while(pow){
        if(pow&1) ans = 1LL*ans*base%mod;
        base = 1LL*base*base%mod;
        pow>>=1;
    }
    return ans;
}
int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    ll n; cin>>n;
    string s; cin>>s;
    if(n%2==1){
        cout << 0 << "\n";
        return 0;
    }
    ll open = 0;
    for(char c : s){
        if(c == '(') open++;
        else open--;
        if(open < 0){
            cout << 0 << "\n";
            return 0;
        }
    }
    ll rem = n - (ll)s.size();
    // Need r more '(' and c more ')' with r + c = rem and r - c = -open
    if(rem < open || (rem - open) % 2 != 0){
        cout << 0 << "\n";
        return 0;
    }
    ll r = (rem - open) / 2;
    VLL fact(rem + 1), invfact(rem + 1);
    fact[0] = 1;
    for(ll i = 1; i <= rem; i++) fact[i] = fact[i - 1] * i % mod;
    invfact[rem] = exp(fact[rem], mod - 2);
    for(ll i = rem; i >= 1; i--) invfact[i - 1] = invfact[i] * i % mod;
    auto C = [&](ll a, ll b) -> ll {
        if(b < 0 || b > a) return 0;
        return fact[a] * invfact[b] % mod * invfact[a - b] % mod;
    };
    // Total paths minus paths that dip below 0 (reflected across -1)
    ll ans = (C(rem, r) - C(rem, r - 1) + mod) % mod;
    cout << ans << "\n";
    return 0;
}
