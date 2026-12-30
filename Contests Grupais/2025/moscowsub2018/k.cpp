#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

using pii = pair<int,int>;

int n, m;
vector<vector<pii>> g;
vector<int> c;
vector<pii> e;
vector<int> is_op;
vector<int> op_edge;
vector<int> is_edge_blocked;
vector<int> vis;
bool ok = true;

void dfs(int u, int color) {
    vis[u] = true;

    if(is_op[u]) {
        c[op_edge[u]] = !color;
        return;
    }

    for(auto [v,e_id] : g[u]) {
        if(vis[v] || is_edge_blocked[e_id]) continue;
        c[e_id] = !color;
        dfs(v,!color);
    }
}

void solve(int u) {
    int nxt = -1;
    int edge = -1;
    for(auto [v,e_id] : g[u]) {
        if(is_edge_blocked[e_id]) continue;
        nxt = v;
        edge = e_id;
        break;
    }

    if(nxt == -1) return;

    c[edge] = 0;
    dfs(nxt,0);
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    cin >> n >> m;

    g = vector<vector<pii>>(n+1);
    c = vector<int>(m, -1);
    e = vector<pii>(m);
    is_op = vector<int>(n+1);
    op_edge = vector<int>(n+1, -1);
    is_edge_blocked = vector<int>(m);
    vis = vector<int>(n+1);

    for(int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        if(u > v) swap(u,v);

        g[u].emplace_back(v,i);
        g[v].emplace_back(u,i);
        e[i] = {u,v};
    }

    set<pii> multi_edges, occur;

    for(auto [u,v] : e) {
        if(occur.count({u,v})) multi_edges.emplace(u,v);
        occur.emplace(u,v);
    }

    set<pii> multi_edges2;

    for(int i = 0; i < m; i++) {
        if(multi_edges.count(e[i])) {
            is_edge_blocked[i] = true;
            if(!multi_edges2.count(e[i])) {
                auto [u,v] = e[i];
                is_op[u] = is_op[v] = true;
                c[i] = 0;
            }else {
                c[i] = 1;
            }
            multi_edges2.insert(e[i]);
        }
    }

    for(int i = 0; i < m; i++) {
        auto [u,v] = e[i];
        if(u == v) {
            is_edge_blocked[i] = true;
            is_op[u] = true;
            op_edge[u] = i;
        }
    }

    for(int u = 1; u <= n; u++) {
        if(vis[u]) continue;
        solve(u);
    }

    for(int u = 1; u <= n; u++) {
        int c0 = false, c1 = false;
        for(auto [v,e_id] : g[u]) {
            if(c[e_id] == 0) c0 = true;
            else if(c[e_id] == 1) c1 = true;
        }

        if(!(c0 && c1)) ok = false;
    }


    if(ok) {
        for(int c : c) cout << (c == 0 ? 'H' : 'T');
        cout << '\n';
    }else {
        cout << "Impossible\n"; 
    }
    return 0;
}
 