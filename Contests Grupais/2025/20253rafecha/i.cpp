#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int q; cin >> q;
    while(q--){
        ll x,k; cin >> x >> k;
        ll cnt = 1, l = 1;
        for(int i = 1; i < 1e4; i++){
            if(cnt*x >= k) {
                cout << i << endl;
                break;
            }

            ll ls = cnt;
            cnt = cnt+l;
            l = ls;
        }
    }    


    return 0;
}