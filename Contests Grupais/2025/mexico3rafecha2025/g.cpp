#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int t; cin >> t;

    while(t--){
        ll aa, bb, ii;
        cin >> aa >> bb >> ii;
        long double a = aa, b = bb, i = ii;


        long double f = ((log(b) - log(a)) / (log(i-1) - log(i)));
        ll ff = f;
        if(f - ff > 1e-9) f++;


        ll n = max(1LL, (ll) f);
        cout << n << endl;
    }


    return 0;
}