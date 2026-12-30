#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

struct DSU{
    vector<int> pai, peso;

    DSU(int n):pai(n+1), peso(n+1){
        for(int i=1; i<=n; i++){
            pai[i]=i;
            peso[i]=1;
        }
    }

    int ff(int x){
        if(pai[x]==x) return x;
        return pai[x]=ff(pai[x]);
    }

    int uu(int x, int y){
        x = ff(x), y = ff(y);
        if(x == y) return peso[x];
        if(peso[y]>peso[x]) swap(x, y);
        pai[y]=x;
        peso[x]+=peso[y];
        return peso[x];
    }
};

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> ori(n+1);
    vector<vector<int> > v(1e6+1);

    for(int i=1; i<=n; i++){
        int x;
        cin >> x;
        ori[i] = x;

        v[x].push_back(i);
    }

    vector<vector<int> > vec(n+1);
    for(int i=0; i<m; i++){
        int a, b;
        cin >> a >> b;
        vec[a].push_back(b);
        vec[b].push_back(a);
    }
    DSU dsu(n);
    vector<int> resp(n+1);
    for(int i=1; i<=1e6; i++){
        if(v[i].empty()) continue;
        for(int j:v[i]){
            for(int k:vec[j]){
                if(ori[k] <= i) dsu.uu(j, k);
            }
        }
        for(int j:v[i]){
             resp[j] = dsu.peso[dsu.ff(j)];   
        }
    }
    for(int i=1; i<=n; i++) cout << resp[i] << endl;
    return 0;
}