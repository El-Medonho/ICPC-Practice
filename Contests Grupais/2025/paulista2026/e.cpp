#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;
ll ans = 0;

bool ok = false;

struct Seg{
    int n;
    vector<ll> tree, lazy, sum;
    int m = 1;

    Seg() {}

    Seg(int n, vector<ll> val){
        while(m < n) m <<=1;
        tree.resize(2*m, 0); lazy.resize(2*m, 0); sum.resize(2*m, 0);
        for(int i = m; i < m+n; i++) sum[i] = val[i-m+1];
        for(int i = m-1; i > 0; i--) sum[i] = sum[2*i] + sum[2*i+1];
    }

    void unlazy(int node){
        if(lazy[node]){
            // if(ok && node >= m){
            //     cout << node << ' ' << sum[node] << ' ' << tree[node] << ' ' << ans << endl;
            // }
            ans -= tree[node];
            tree[node] = sum[node]-tree[node];
            ans += tree[node];
            if(node < m){
                lazy[2*node]^=1;
                lazy[2*node+1]^=1;
            }
        }
        lazy[node] = 0;
    }

    void upd(int node, int l, int r, int a, int b){
        unlazy(node);
        if(a>r || b<l) return;
        if(l >= a && r <= b){
            lazy[node] ^= 1;
            unlazy(node);
            return;
        }
        int mid = (l+r)/2;
        upd(2*node, l, mid, a, b);
        upd(2*node+1, mid+1, r, a, b);
        tree[node] = tree[2*node]+tree[2*node+1];
    }

    void upd(int l, int r){
        upd(1, 1, m, l, r);
    }
};

struct HLD{
    int n, cont = 0;
    vector<int> sub, pai, heavy, chain, pos;
    vector<ll> v;
    vector<vector<int>> vec;
    Seg seg;

    HLD(int n): n(n), sub(n+1), pai(n+1), heavy(n+1), chain(n+1), 
    pos(n+1), vec(n+1), v(n+1) {}

    void add_edge(int a, int b) {
        vec[a].push_back(b);
        vec[b].push_back(a);
    }

    void dfs(int x, int p){
        sub[x] = 1;
        int maior = 0;
        for(int i: vec[x]){
            if(i == p) continue;
            dfs(i, x);
            if(sub[i]>maior) maior = sub[i], heavy[x]=i;
            pai[i]=x;
            sub[x]+=sub[i];
        }
    }

    void hld(int x, int atual){
        chain[x]=atual;
        pos[x]=++cont;

        if(heavy[x]) hld(heavy[x], atual);
        for(int i: vec[x]){
            if(i==heavy[x] || i == pai[x]) continue;
            hld(i, i);
        }
    }

    void build(vector<ll> val){
        dfs(1, 0);
        hld(1, 1);
        vector<ll> nval(n+1, 0);
        for(int i = 0; i < n; i++) nval[pos[i+1]] = val[i];
        // for(int i = 1; i <= n; i++) cout << pos[i] << ' ';
        // cout << endl;
        seg = Seg(n, nval);
    }

    void upd_path(int a, int b){
        while(chain[a]!=chain[b]){
            if(pos[chain[a]]< pos[chain[b]]) swap(a, b);
            seg.upd(pos[chain[a]], pos[a]);
            a = pai[chain[a]];
        }
        if(pos[a]>pos[b]) swap(a, b);
        // cout << pos[a] << ' ' << pos[b] << endl;
        seg.upd(pos[a], pos[b]);
        // ok = true;
        seg.upd(pos[a], pos[a]);
        // ok = false;
    }
};

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n,q; cin >> n >> q;
    vector<vector<pair<int,int>>> graph(n);
    vector<ll> val(n, 0);

    HLD hld(n);

    for(int i = 0; i < n-1; i++){
        int a,b,c; cin >> a >> b >> c; a--; b--;
        hld.add_edge(a+1, b+1);
        graph[a].emplace_back(b, c);
        graph[b].emplace_back(a, c);
    }

    auto dfs = [&](auto&& self, int cc, int last, int w) -> void{
        val[cc] = w;
        for(auto[j, c]: graph[cc]){
            if(j == last) continue;
            self(self, j, cc, c);
        }
        return;
    };

    dfs(dfs, 0, 0, 0);

    // for(int i = 0; i < n; i++) cout << val[i] << ' ';
    // cout << endl;
    hld.build(val);

    // cout << endl;
    while(q--){
        int a,b; cin >> a >> b;
        hld.upd_path(a, b);
        cout << hld.seg.tree[1] << endl;
    }

    return 0;
}