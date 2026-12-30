#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    ll n,c,k; cin >> n >> c >> k;
    ll b = k/c+1;

    ll ans = 0, last = -1;
    for(int i = 0; i < n; i++){
        ll x; cin >> x;
        if(last == -1){
            ans += k+c;
            last = x;
            continue;
        }

        if(x-last <= b){
            ans += (x-last)*c;
            last = x;
        }
        else {
            ans += k+c;
            last = x;
        }
    }

    cout << ans << endl;

    return 0;
}