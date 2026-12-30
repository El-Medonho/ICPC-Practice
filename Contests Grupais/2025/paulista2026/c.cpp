#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    ll n,m; cin >> n >> m;
    n *= 8; n/=m;
    cout << n << endl;

    return 0;
}