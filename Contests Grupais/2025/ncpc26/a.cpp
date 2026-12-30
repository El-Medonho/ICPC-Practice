#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> v(n);

    for(int &i:v) cin >> i;

    vector<int> resp, used(n);
    for(int k=1; k<n-n/2+1; k++){
        for(int &i:used) i = 0;
        int j = k;
        int i = 0;
        int nao = 0;
        int diff = v[j] - v[i];
       // cout << i << ' ' << j << ' ' << diff << endl;
        while(j<n){
            while(i<n && used[i]) i++;
            while(j<n && (j<i || used[j] || v[j]-v[i]!=diff)) j++;
            if(i == n || j == n) break;
            used[i] = 1, used[j] = 1;
            i++, j++;
        }
        for(int i:used) nao |= (!i);
        if(!nao) resp.push_back(diff);
    }
    sort(resp.begin(), resp.end());
    resp.erase(unique(resp.begin(), resp.end()), resp.end());

    if(resp.size() == 0 || (resp.size() == 1 && resp[0] == 0) ){
        cout << 0 << endl;
    }else{
        cout << (resp[0]==0?resp.size()-1:resp.size()) << endl;
        for(int i:resp){
            if(i==0) continue;
            cout << i << endl;
        }
    }


    return 0;
}