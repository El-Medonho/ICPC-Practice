#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n; cin >> n;

    vector<vector<pair<int,int>>> roads(n);

    for(int i = 1; i < n; i++){
        int x,y,c; cin >> x >> y >> c; x--;y--;
        roads[x].emplace_back(y, c);
        roads[y].emplace_back(x, c);
    }

    vector<int> deg(n, 0);
    int m; cin >> m;
    for(int i = 0; i < m; i++){
        int x,y; cin >> x >> y; x--; y--;
        deg[x]++; deg[y]++;
    }

    ll ans = 0;

    auto dfs = [&](auto &&self, int cc, int last) -> int {
        int qtt = deg[cc]%2;
        for(auto [j, c]: roads[cc]){
            if(j == last) continue;
            if(self(self, j, cc)){
                qtt++;
                ans += c;
            }
        }  
        qtt %= 2;
        return qtt;
    };

    dfs(dfs, 0, 0);

    cout << ans << endl;

    return 0;
}