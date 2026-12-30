#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

using pii = pair<int,int>;

template<class T> struct Point{
    typedef Point P;
    int i;
    T x, y;
    explicit Point(T x=0, T y=0, int i) : x(x), y(y) {}
    T cross(P p) { return x*p.y - y*p.y;}
    T cross(P a, P b) const {return (a-*this).cross(b-*this);}
};
using P = Point<int>;

vector<P> ch(vector<P> &v){
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    if(v.size() <= 1) return v;

    vector<P> up, lw, cv;

    int n = int(v.size());
    for(int i =0; i<n; i++) {
        while(lw.size()>1 && v[i].cross(lw[lw.size()-2],
        lw[lw.size()-1])>= 0) lw.pop_back();
        lw.push_back(v[i]);
    }
    for(int i=n-1; i>=0; i--){
        while(up.size()>1 && v[i].cross(up[up.size()-2],
        up[up.size()-1])>=0) up.pop_back();
        up.push_back(v[i]);
    }
    lw.pop_back();
    up.pop_back();
    cv = up;
    for(P i:lw) cv.push_back(i);
    return cv;
}

struct BCT {
    int n, t;
    vector<vector<int>> g, blocks, bct;
    vector<vector<pair<int,int>>> edgblocks;
    stack<int> s;
    stack<pair<int,int>> s2;
    vector<int> id, art, pos;

    BCT(const vector<vector<int>> &g) : n((int)g.size()), g(g), id(n,-1), art(n), pos(n){
        build();
    }

    int dfs(int i, int p=-1) {
        int lo = id[i] = t++;
        s.push(i);

        if(p!=-1) s2.emplace(i,p);
        for(int j:g[i]) if(j!=p && id[j]!=-1) s2.emplace(i,j);

        for(int j:g[i]) {
            if(j==p) continue;
            if(id[j]==-1){
                int val=dfs(j,i);
                lo=min(lo, val);

                if(val>=id[i]){
                    art[i]++;
                    blocks.emplace_back(1,i);
                    while(blocks.back().back()!=j) blocks.back().push_back(s.top()),s.pop();
                    edgblocks.emplace_back(1, s2.top()), s2.pop();
                    while(edgblocks.back().back()!=pair(j,i))
                        edgblocks.back().push_back(s2.top()), s2.pop();
                }
            }
            else lo=min(lo,id[j]);
        }
        if(p==-1 && art[i]) art[i]--;
        return lo;
    }

    void build() {
        t=0;
        for(int i =0; i <n; i++) if(id[i]==-1) dfs(i,-1);

        bct.resize(blocks.size());
        for(int i =0;i<n;i++) if(art[i]) pos[i]=bct.size(), bct.emplace_back();

        for(int i=0; i<(int)blocks.size(); i++) {
            for(int j:blocks[i]){
                if(!art[j]) pos[j]=i;
                else bct[i].push_back(pos[j]), bct[pos[j]].push_back(i);
            }
        }
    }
};

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<pii> pts(n);
    vector<vector<int>> g(n);

    for(int i = 0; i < n; i++) {
        auto& [x,y] = pts[i];
        cin >> x >> y;
    }

    vector<pii> edges(m);
    for(int i = 0; i < m; i++) {
        auto& [u,v] = edges[i];
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    int k;
    cin >> k;

    vector<pii> q(k);
    for(auto& [x,y] : q) cin >> x >> y;

    string ans;

    BCT bct(g);

    for(int i = 0; i < bct.blocks.size(); i++) {
        if(bct.blocks[i].size() <= 2) continue;

        vector<P> points(bct.blocks[i].size());
        for(int j = 0; j < points.size(); j++) {
            points[j] = {
                pts[bct.blocks[i][j]].first,
                pts[bct.blocks[i][j]].second,
                bct.blocks[i][j]
            };
        }

        vector<P> convex_hull = ch(points);

        vector<vector<int>> block;
    }

    cout << ans << '\n';
    return 0;
}