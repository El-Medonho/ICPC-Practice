#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n,m; cin >> n >> m;

    vector<int> comp(n);
    for(int &i: comp) cin >> i;

    vector<pair<int,int>> q(n);
    for(int i = 0; i < n; i++){
        q[i].first = comp[i];
        cin >> q[i].second; q[i].second--;
    }

    sort(q.rbegin(), q.rend());

    vector<pair<int,int>> jury(m);
    for(int i = 0; i < m; i++){
        cin >> jury[i].first >> jury[i].second;
    }
    
    int l = 1, r = n;
    int ans = -1;
    
    while(l <= r){
        int md = (l+r)/2;
        set<pair<int,int>> st;
        vector<int> uses(m, md);

        for(int i = 0; i < m; i++){
            st.emplace(jury[i].first, i);
        }

        bool ok = true;

        for(auto[c, d]: q){
            int mn = (st.lower_bound({c, 0}) == st.end()) ? n+1 : (*st.lower_bound({c, 0})).second;
            if((jury[d].second >= c && jury[d].first < ((mn == n+1) ? 1e9 : jury[mn].first) && uses[d] > 0)) mn = d;
            
            if(mn == n+1){
                ok = false;
                break;
            } 

            uses[mn]--;
            if(uses[mn] == 0) st.erase({jury[mn].first, mn});  
        }

        if(ok){
            ans = md;
            r = md-1;
        } else{
            l = md+1;
        }
    }

    cout << ans << endl;


    return 0;
}