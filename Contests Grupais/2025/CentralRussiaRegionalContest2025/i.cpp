#include "bits/stdc++.h"

using namespace std;

// #define endl '\n'
typedef long long ll;

signed solve(int TEST_CASE){

    ll n, x, y, w, h; cin >> n >> x >> y >> w >> h;

    ll di = -1, dd = -1;

    for(ll i = 0; i * i <= n; i++){
        ll j = n - i*i;
        ll k = sqrtl(j); k--;
        for(int cnt = 0; cnt < 4; cnt++, k++){
            if(k*k == j){
                // cout << i << ' ' << k << endl;
                ll d = __gcd(i, k);
                if((i/d%2) == (k/d%2)){
                    if(dd == -1) dd = d;
                    else dd = __gcd(dd, d);
                } else {
                    if(di == -1) di = d;
                    else di = __gcd(di, d);
                }
            }
        }
    }

    assert(di == -1);

    if(dd == -1){
        if(x <= 0 && y <= 0 && x+w >= 0 && y+h >= 0) cout << 1 << '\n';
        else cout << 0 << '\n';
        return 0;
    }

    ll ans = 0;
    y += 2e9*dd; x += 2e9*dd;

    // cout << dd << endl;

    for(ll i = x, cnt = 0; cnt <= w; cnt++, i++){
        if(i%dd) continue; 

        ll cans = (y+h)/dd - (y-1)/dd;
        // cout << i << ' ' << cans << endl;

        if((y+h)/dd%2 != i/dd%2) cans = (cans)/2;
        else cans = (cans+1)/2;

        ans += cans;
    }

    cout << ans << endl;

    return 0;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    for(int i = 1; i <= t; i++) solve(i);

    return 0;
}