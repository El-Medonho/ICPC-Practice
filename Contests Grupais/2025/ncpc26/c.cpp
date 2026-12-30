#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int x,y; cin >> x >> y;
    int xl, yl; cin >> xl >> yl;

    int xn = xl-x, yn = yl-y;
    vector<string> ans(0);

    if(abs(xn) > abs(yn)){
        if(xn < 0) {
            ans.push_back("W");
        }
        else ans.push_back("E");
    }

    if(abs(yn) > abs(xn)){
        if(yn < 0) {
            ans.push_back("S");
        }
        else ans.push_back("N");
    }

    if(abs(xn) > 0 && abs(yn) > 0){
        if(xn > 0 && yn > 0) ans.push_back("NE");
        if(xn > 0 && yn < 0) ans.push_back("SE");
        if(xn < 0 && yn > 0) ans.push_back("NW");
        if(xn < 0 && yn < 0) ans.push_back("SW");
    }

    for(string s: ans) cout << s << endl;


    return 0;
}