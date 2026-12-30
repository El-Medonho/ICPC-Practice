#include "bits/stdc++.h"

using namespace std;

typedef long long ll;
#define endl '\n'

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    string s; cin >> s;

    
    vector<vector<int>> dig(10);
    
    int INF = 1e9;

    for(int i = s.size()-1; i > -1; i--){
        int x = s[i]-'0';
        dig[x].push_back(i);
    }

    for(int i = 0; i < s.size(); i++){
        int x = s[i] - '0';

        int mx = INF, mn = INF+5;
        for(int d = x+1; d < 10; d++) {
            if(dig[d].size()) mx = min(mx, dig[d].back());
        }

        for(int d = 0; d < x; d++) {
            if(dig[d].size()) mn = min(mn, dig[d].back());
        }

        if()
    }


    return 0;
}