#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n;
    cin >> n;

    vector<ll> b(n+2);

    for(ll& bi : b) cin >> bi;

    sort(b.begin(), b.end());

    ll s = b.back();
    ll sum = 0;
    ll m = -1;

    for(int i = 0; i < n+1; i++) {
        sum += s-b[i];
    }

    for(int i = 0; i < n+1; i++) {
        if(i != 0) {
            if(sum-(s-b[i]) == s && b[i] == s-b[0]) {
                m = b[i];
                break;
            }
        }else {
            if(sum-(s-b[i]) == s && b[i] == s-b[1]) {
                m = b[i];
                break;
            }
        }
    }
    
    vector<ll> a;
    a.reserve(n);
    
    bool got_s = false, got_m = false;
    
    for(ll& bi : b) {
        if(bi == s && !got_s) {
            got_s = true;
        }else if(bi == m && !got_m) {
            got_m = true;
        }else {
            a.push_back(s-bi);
        }
    }

    sort(a.begin(), a.end());

    cout << s << ' ' << m << '\n';
    
    for(ll& ai : a) cout << ai << ' ';
    cout << '\n';

    return 0;
}