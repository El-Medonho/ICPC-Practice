#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n; cin >> n;
    ll sum1 = 0, sum2 = 0;
    int mx = 0;

    for(int i = 0; i < n; i++){
        int a,b; cin >> a >> b;
        mx = max(mx, a+b);
        sum1 += a;
        sum2 += b;
    }

    ll ans = abs(sum1-sum2);

    ll dd = 2*mx - (sum1+sum2);
    // dd *= 2;

    cout << max(dd, ans) << endl;


    return 0;
}