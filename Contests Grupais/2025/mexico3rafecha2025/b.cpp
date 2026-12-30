#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n; cin >> n;
    
    ll ans = 0;

    for(int i = 0; i < n; i++){
        ll x; cin >> x;
        ans += x * (i+1) * (n-i);
    }

    cout << ans << endl;


    return 0;
}