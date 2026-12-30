#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<ll> c(n);
    for(ll& ci : c) cin >> ci;

    sort(c.rbegin(), c.rend());

    vector<ll> discount(300001);

    for(int x = 1; x <= n; x++) {
        for(int i = x-1; i < n; i += x) {
            discount[x] += c[i];
        }
    }

    // for(ll x : discount) cout << x << ' ';
    // cout << '\n';

    ll total = accumulate(c.begin(), c.end(), 0ll);

    while(m--) {
        int x;
        double y;
        cin >> x >> y;

        cout << fixed << setprecision(15) << total-discount[x]*(1-y) << '\n';
    }

    return 0;
}