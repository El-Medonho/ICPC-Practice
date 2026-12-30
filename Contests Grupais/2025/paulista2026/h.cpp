#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n; cin >> n;

    int t = 0;

    bool p1 = true, p2= true;
    while(n--){
        int x; cin >> x;
        t += x;
        if(t <= 300 && t > 120 && p1){
            t += 180;
            p1 = false;
        }
        if(t <= 15*60 && t > 12*60 && p2){
            t += 180;
            p2 = false;
        }
    }

    cout << t << endl;


    return 0;
}