#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);
    
    int n; cin >> n;

    vector<pair<int,int>> constr(n);
    for(int i = 0; i < n; i++){
        cin >> constr[i].first >> constr[i].second;
    }

    set<pair<int,int>> st;
    uniform_int_distribution<int> uid(1, n);

    int max_iter = 10*n;
    int cnt = 0;

    while(cnt * max_iter < 1e6){
        int iter = 0;
        while(st.size() < n && iter < max_iter){
            int x = uid(rng), y = uid(rng);
            st.emplace(x, y); bool ok = false;
            for(auto [a, b]: constr){
                if(st.find({a-x, b-y}) != st.end()) ok = true;
            }
            if(ok) st.erase({x, y});
            iter++;
        }
        if(st.size() == n) {
            cout << "YES\n";
            for(auto[a, b]: st) cout << a << ' ' << b << endl;
            return 0;
        }
        cnt++;
    }

    cout << "NO\n";

    return 0;
}