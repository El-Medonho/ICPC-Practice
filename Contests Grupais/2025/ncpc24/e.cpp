#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n; cin >> n;

    vector<pair<int,int>> arr(n);

    for(int i = 0; i < n; i++){
        cin >> arr[i].first >> arr[i].second;
    }

    sort(arr.begin(), arr.end());

    bool rev = false;
    string ans = "";

    for(int i = 1; i < n; i++){
        if(arr[i].first == arr[i-1].first){
            rev = true;
        }
    }

    if(rev){
        for(int i = 0; i < n; i++) swap(arr[i].first, arr[i].second);
    }
    sort(arr.begin(), arr.end());

    int x = 0, y = 0, cc = 0;

    while(cc < n){
        if(x < arr[cc].first){
            if(rev) ans += '^';
            else ans += '>';
            x++;
        } 
        else if(y != arr[cc].second){
            if(y < arr[cc].second){
                if(rev) ans += '>';
                else ans += '^';
                y++;
            } else {
                if(rev) ans += '<';
                else ans += 'v';
                y--;
            }
        }
        else cc++;
    }

    cout << ans << endl;

    return 0;
}