#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

int hopcroftKarp(vector<vector<int>> &g, vector<int> &r){
    int n = g.size(), res = 0;
    vector<int> l(n, -1), q(n), d(n);
    auto dfs = [&](auto f, int u) -> bool {
        int t = exchange(d[u], 0) + 1;
        for(int v:g[u])
            if(r[v] == -1 || (d[r[v]] == t && f(f, r[v])))
                return l[u] = v, r[v] = u, 1;
        return 0;
    };
    for(int t = 0, f = 0;;t = f = 0, d.assign(n, 0)){
        for(int i=0; i<n; i++) if(l[i]==-1) q[t++] = i, d[i]=1;
        for(int i=0; i<n; i++) for(int v:g[q[i]]) {
            if(r[v]==-1) f = 1;
            else if(!d[r[v]]) d[r[v]] = d[q[i]] + 1, q[t++] = r[v];
        }
        if(!f) return res;
        for(int i=0; i<n; i++) if(l[i]==-1) res += dfs(dfs, i);
    }
}

vector<int> cover(vector<vector<int>> &g, int n, int m){
    vector<int> match(m, -1);
    int res = hopcroftKarp(g, match);
    // vector<bool> lfound(n, true), seen(m);
    // for(int it:match) if(it!=-1) lfound[it]=false;
    // vector<int> q, cover;
    // for(int i=0; i<n; i++) if(lfound[i]) q.push_back(i);
    // while(!q.empty()){
    //     int i = q.back(); q.pop_back();
    //     lfound[i]=1;
    //     for(int e:g[i]) if(!seen[e] && match[e]!=-1){
    //         seen[e]=true;
    //         q.push_back(match[e]);
    //     }
    // }
    // for(int i=0; i<n; i++) if(!lfound[i]) cover.push_back(i);
    // for(int i=0; i<m; i++) if(seen[i]) cover.push_back(n+i);
    // assert(cover.size() == res);
    // return cover;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);
    
    int n;
    cin >> n;

    vector<int> P(n), S(n);

    for(int i=0; i<n; i++){
        cin >> P[i] >> S[i];
    }
    sort(P.begin(), P.end());
    sort(S.begin(), S.end());
    P.erase(unique(P.begin(), P.end()), P.end());
    S.erase(unique(S.begin(), S.end()), S.end());
    
    vector<vector<int> > gP(n), gS(n);

    for(int i=0; i<P.size(); i++){
        for(int j=1; j<=P[i]/2; j++){
            if(P[i]-j>n) continue;
            gP[j-1].push_back(P[i]-j-1);
        }
    }

    for(int i=0; i<n; i++){
        if(gP[i].empty()) continue;
        cout << i << endl;
        for(int j:gP[i]) cout << j << ' ';
        cout << endl << endl;
    }

    // for(int i=0; i<S.size(); i++){
    //     for(int j=0; j<S[i]/2; j++){
    //         gS[j].push_back(S[i]-j);
    //     }
    // }

    vector<int> respP = cover(gP, n, n);
    // vector<int> respS = cover(gS, n, n);

    // for(int i:respP) cout << i << ' ';
    // cout << endl;

    // for(int i:respS) cout << i << ' ';
    // cout << endl;

    return 0;
}