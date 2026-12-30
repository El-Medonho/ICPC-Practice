#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> v(n+1);
    v[2]=1, v[3]=1, v[0]=1;

    for(int i=4; i<=n; i++){
        v[i] = (v[i-2] || v[i-3]);
    }

    vector<int> resp;

    while(n){
        if(n>=2 && v[n-2]) resp.push_back(2), n-=2;
        else if(n>=3 && v[n-3]) resp.push_back(3), n-=3;
        else {
            resp.clear();
            break;
        }
    }
    cout << resp.size() << endl;
    for(int i:resp) cout << i << ' ';
    cout << endl;
    return 0;
}