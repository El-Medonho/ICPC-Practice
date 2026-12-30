#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    ll n,m,t; cin >> n >> m >> t;

    ll x = 0;

    ll q = t/5, r = t%5;

    q -= n-m; 
    if(q < 0) {
        q = 0, r = 0;
    }
    // q--;
    x += q/n; x *= m; x += min(m, q%n);
    x *= 5;
    if(q%n < m) x += r;

    ll y = 0;

    q = t/5, r = t%5;
    // q--;
    y += q/n; y *= m; y += min(m, q%n);
    y *= 5;
    if(q%n < m) y += r;

    cout << x << ' ' << y << endl;



    return 0;
}