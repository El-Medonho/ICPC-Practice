#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

string print(__int128_t cc){
    string s = "";
    if(cc == 0) return "0"; 
    while(cc){
        s += '0' + (cc%10);
        cc /= 10;
    }

    reverse(s.begin(), s.end());

    return s;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    __int128_t ans = 0;
    int n,m; cin >> n >> m;

    vector<ll> a(n), b(m);

    for(ll &i: a) cin >> i;
    for(ll &i: b) cin >> i;

    vector<__int128_t> sum(m+1, 0);

    for(int i = m-1; i > -1; i--){
        sum[i] = sum[i+1];
        sum[i] += b[i];
    }

    for(__int128_t i = 0; i < min(n, m); i++){
        ans += sum[i+1] *  ((__int128_t)a[i]) * (i+1); 
    }

    cout << print(ans) << endl;
    


    return 0;
}