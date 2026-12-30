#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

const int mod = 998244353;

ll expo(ll b, ll e){
    ll ans = 1;
    while(e){
        if(e&1) ans = ans*b%mod;
        b = b*b%mod;
        e>>=1;
    }
    return ans;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    vector<ll> fat(1e6+10, 1), inv(1e6+10, 1);
    for(int i = 1; i <= 1e6+5; i++){
        fat[i] = fat[i-1]*i%mod;
        inv[i] = inv[i-1] * expo(i, mod-2)%mod;
    }

    auto escolhe = [&](ll n, ll k) -> ll {
        return fat[n] * inv[k] % mod * inv[n-k] % mod;
    };

    int t; cin >> t;
    while(t--){
        int n,k; cin >> n >> k;
        cout << escolhe(n+1, k+1) << endl;
    }


    return 0;
}