#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);
    int n;
    cin >> n;

    vector<pair<pair<int, int>, char> > v(n);

    for(int i=0; i<n; i++){
        cin >> v[i].first.first >> v[i].first.second >> v[i].second;
    }

    int lmin = 1001, rmax = 0;
    for(int x = 1; x<=1000; x++){
        int poss = 1;
        for(int i=0; i<n; i++){
            auto [sla, c] = v[i];
            auto [a, b] = sla;

            if(c == 'A'){
                if(abs(x - a) >= abs(x - b)) { poss = 0; break; }
            }else if(c == 'B'){
                if(abs(x - a) <= abs(x - b)) { poss = 0; break; }
            }else{
                if(abs(x - a) != abs(x - b)) { poss = 0; break; }
            }
        }
        if(poss) lmin = min(lmin, x), rmax = max(rmax, x);
    }
    if(lmin > rmax){
        cout << '*' << endl;
    }else{
        cout << lmin << ' ' << rmax << endl;
    }

    return 0;
}