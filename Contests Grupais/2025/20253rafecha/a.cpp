#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int l, r, k;

    cin >> l >> r >> k;
    int resp = 0;
    for(int i=l; i<=r; i++){
        if(i%k == 0) resp++;
    }
    cout << resp << endl;

    return 0;
}