#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

void print128(__int128_t x){
    vector<int> v;
    while(x){
        v.push_back(x%10);
        x/=10;
    }
    reverse(v.begin(), v.end());
    for(int i:v) cout << i;
}

signed solve(int TEST_CASE){

    int n, k; cin >> n >> k;

    vector<int> p(0), arr(n, -1), vis(n, 0); p.reserve(n);

    for(int i = k-1; i > -1; i--){
        for(int j = i; j < n; j+=k) p.push_back(j);
    }

    reverse(p.begin(), p.end());

    for(int i = 0; i < n; i++){
        arr[p[i]] = i;
    }

    __int128_t ans = 1;

    for(int i = 0; i < n; i++){
        // cout << arr[i] << ' ';
        if(vis[i]) continue;
        int cc = i;
        __int128_t cnt = 0;
        do{
            cnt++;
            vis[cc] = 1;
            cc = arr[cc];
        } while(cc != i);

        ans = ans*cnt/__gcd(ans, cnt);
        // cout << cnt << endl;
    }
    // cout << endl;

    print128(ans);
    cout << endl;

    return 0;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    for(int i = 1; i <= t; i++) solve(i);

    return 0;
}