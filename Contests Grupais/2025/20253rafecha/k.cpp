#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> l(n), r(n);

    for(int& li : l) cin >> li;
    for(int& ri : r) cin >> ri;

    sort(l.begin(), l.end());
    sort(r.begin(), r.end());

    int ans = 0;

    for(int i = 0; i < n; i++) {
        if(k - (l[i]+r[i]) >= 0) {
            ans++;
            k -= (l[i]+r[i]);
        }
    }

    cout << ans << '\n';

    return 0;
}