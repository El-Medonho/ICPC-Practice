#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

const int inf = 1e9+5;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n,m,k; cin >> n >> m >> k;

    k = min(k, n);

    vector<vector<tuple<int,int,int>>> graph(n);

    vector<pair<int,int>> edge(m);

    for(int i = 0; i < m; i++){
        int a,b,c; cin >> a >> b >> c;

        graph[a].emplace_back(b, c, i);
        edge[i] = {c, i};
    }

    sort(edge.begin(), edge.end());
    int l = 0, r = m-1;
    int ans = inf;

    auto ff = [&](int md) -> int {
        int best = inf;
        priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<tuple<int,int,int>>> pq;
        vector<vector<int>> dist(n, vector<int>(k, inf)); dist[0][0] = 0;
        pq.emplace(0, 0, 0);
    
        while(!pq.empty()){
            auto[d, kl, cc] = pq.top(); pq.pop();
            if(d < dist[cc][kl]) continue;
            if(cc == n-1) best = min(best, d);

            for(auto[j, w, ind]: graph[cc]){
                int nk = kl;
                if(ind <= md) w = 0, nk++; 
                if(nk > k) continue;
                if(d + w < dist[j][nk]){
                    dist[j][nk] = d + w;
                    pq.emplace(d+w, nk, j);
                }
            }
        }

        return best;
    };

    while(r-l >= 5){
        int md = (l+r)/2;
        int hh = ff(md), hh2 = ff(md+1);
        ans = min(ans, hh); ans = min(ans, hh2);
        if(hh == inf || hh > ff(md+1)){
            l = md;
        } else r = md+1;
        
    }
    for(int i =l+1; i <= r; i++){
        int hh = ff(i);
        ans = min(ans, hh);
        if(ff(l) > ff(i)) l = i;
    }

    cout << ans << endl;


    return 0;
}