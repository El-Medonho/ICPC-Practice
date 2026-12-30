#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    const ll mod = 998244353;

    int n;
    cin >> n;
    
    vector<int> a(n);
    for(int& ai : a) cin >> ai;

    vector<ll> dp(n+1), sum(1e5+1);
    dp[0] = 1;

    for(int i = 1; i <= n; i++) {
        dp[i] = (dp[i-1] + sum[a[i-1]]) % mod;
        sum[a[i-1]] = (sum[a[i-1]] + dp[i-1]) % mod;
    }

    cout << dp[n] << '\n';

    return 0;
}