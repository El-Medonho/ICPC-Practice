#include "bits/stdc++.h"

using namespace std;

typedef long long ll;
#define endl '\n'

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int h, m, s;
    cin >> h >> m >> s;

    int sec = h * 3600 + m * 60 + s;

    int met = 2 * 3600 + 30 * 60;

    if(sec > met){
        cout << '+' << endl;
    }else if(sec<met){
        cout << '-' << endl;
    }else{
        cout << '=' << endl;
    }

    return 0;
}