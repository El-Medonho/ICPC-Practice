#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    ll n, p;
    cin >> n >> p;

    n -= p;

    ll half = n/2;
    ll ans = 2*(half-(half/p)*p);
    if(ans == p) ans = 0;

    cout << ans << '\n';


    return 0;
}