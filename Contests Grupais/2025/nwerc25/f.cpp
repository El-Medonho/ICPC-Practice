#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n; cin >> n;
    vector<int> a(n), b(n);
    int as = 0, bs = 0;
    for(int i = 0; i < n; i++){
        int x, y; cin >> x >> y;
        as += x, bs += y;
        a[i] = x, b[i] = y;
    }

    for(int i = 0; i < n; i++){
        as -= a[i];
        if(bs - as <= b[i]){
            cout << i+1 << endl;
            return 0;
        }
        as += a[i];
    }

    cout << "impossible\n";

    return 0;
}