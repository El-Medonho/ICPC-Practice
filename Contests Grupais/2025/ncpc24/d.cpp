#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

const int mxn = 1e6;

int n, k, bit[mxn];

void upd(int x, int val){
    for(; x<=n*k; x+=x&-x) bit[x]=max(bit[x], val);
}

int sum(int x){
    int resp = 0;
    for(; x; x-=x&-x) resp = max(resp, bit[x]);
    return resp;
}


signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    cin >> n >> k;

    vector<int> v(n*k+1);
    vector<vector<int> > nums(n+1);

    for(int i=1; i<=n*k; i++) cin >> v[i];
    for(int i=1; i<=n*k; i++){
        int x;
        cin >> x;
        nums[x].push_back(i);
    }
    // for(int i=1; i<=n*k; i++){
    //     cout << sum(i) << ' ';
    // }
    // cout << endl;
    for(int i=1; i<=n*k; i++){
        vector<int> values;
        for(int j:nums[v[i]]){
            int prefix = sum(j-1);
            values.push_back(prefix+1);
        }
        int k = 0;
        for(int j:nums[v[i]]){
            upd(j, values[k++]);
        }
        // for(int j=1; j<=n*k; j++){
        //     cout << sum(j) << ' ';
        // }
        // cout << endl;
    }
    cout << sum(n*k) << endl;

    return 0;
}