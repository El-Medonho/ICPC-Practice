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

    int l = 0, r = n-1;

    if(n == 1){
        cout << 0 << ' ' << v[0] << endl;
        return 0;
    }

    int pos = -1, val = -1;

    bool ok = true;
    while(l<r){
        if(v[l] == v[r]){
            l++, r--;
        }else{
            if(pos!=-1){
                ok = false;
                break;
            }
            pos = l, val = v[r];
            r--;
        }
    }
    if(ok){
        if(l == r && pos == -1){
            cout << l << ' ' << v[l] << endl;
            return 0;
        }else if(pos == -1){
            cout << l << ' ' << v[r] << endl;
            return 0;
        }
    
        cout << pos << ' ' << val << endl;
        return 0;
    }

    pos = -1, val = -1;
    l = 0, r = n-1;
    while(l<r){
        if(v[l] == v[r]){
            l++, r--;
        }else{
            if(pos!=-1){
                cout << -1 << endl;
                return 0;
            }
            pos = r+1, val = v[l];
            l++;
        }
    }
    if(l == r && pos == -1){
        cout << l << ' ' << v[l] << endl;
        return 0;
    }else if(pos == -1){
        cout << l << ' ' << v[r] << endl;
        return 0;
    }

    cout << pos << ' ' << val << endl;

    return 0;
}