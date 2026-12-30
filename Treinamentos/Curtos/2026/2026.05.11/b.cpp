// ⢸⣿⣿⣿⣿⠃⠄⢀⣴⡾⠃⠄⠄⠄⠄⠄⠈⠺⠟⠛⠛⠛⠛⠻⢿⣿⣿⣿⣿⣶⣤⡀⠄
// ⢸⣿⣿⣿⡟⢀⣴⣿⡿⠁⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⣸⣿⣿⣿⣿⣿⣿⣿⣷
// ⢸⣿⣿⠟⣴⣿⡿⡟⡼⢹⣷⢲⡶⣖⣾⣶⢄⠄⠄⠄⠄⠄⢀⣼⣿⢿⣿⣿⣿⣿⣿⣿⣿
// ⢸⣿⢫⣾⣿⡟⣾⡸⢠⡿⢳⡿⠍⣼⣿⢏⣿⣷⢄⡀⠄⢠⣾⢻⣿⣸⣿⣿⣿⣿⣿⣿⣿
// ⡿⣡⣿⣿⡟⡼⡁⠁⣰⠂⡾⠉⢨⣿⠃⣿⡿⠍⣾⣟⢤⣿⢇⣿⢇⣿⣿⢿⣿⣿⣿⣿⣿
// ⣱⣿⣿⡟⡐⣰⣧⡷⣿⣴⣧⣤⣼⣯⢸⡿⠁⣰⠟⢀⣼⠏⣲⠏⢸⣿⡟⣿⣿⣿⣿⣿⣿
// ⣿⣿⡟⠁⠄⠟⣁⠄⢡⣿⣿⣿⣿⣿⣿⣦⣼⢟⢀⡼⠃⡹⠃⡀⢸⡿⢸⣿⣿⣿⣿⣿⡟
// ⣿⣿⠃⠄⢀⣾⠋⠓⢰⣿⣿⣿⣿⣿⣿⠿⣿⣿⣾⣅⢔⣕⡇⡇⡼⢁⣿⣿⣿⣿⣿⣿⢣
// ⣿⡟⠄⠄⣾⣇⠷⣢⣿⣿⣿⣿⣿⣿⣿⣭⣀⡈⠙⢿⣿⣿⡇⡧⢁⣾⣿⣿⣿⣿⣿⢏⣾
// ⣿⡇⠄⣼⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠟⢻⠇⠄⠄⢿⣿⡇⢡⣾⣿⣿⣿⣿⣿⣏⣼⣿
// ⣿⣷⢰⣿⣿⣾⣿⣿⣿⣿⣿⣿⣿⣿⣿⢰⣧⣀⡄⢀⠘⡿⣰⣿⣿⣿⣿⣿⣿⠟⣼⣿⣿
// ⢹⣿⢸⣿⣿⠟⠻⢿⣿⣿⣿⣿⣿⣿⣿⣶⣭⣉⣤⣿⢈⣼⣿⣿⣿⣿⣿⣿⠏⣾⣹⣿⣿
// ⢸⠇⡜⣿⡟⠄⠄⠄⠈⠙⣿⣿⣿⣿⣿⣿⣿⣿⠟⣱⣻⣿⣿⣿⣿⣿⠟⠁⢳⠃⣿⣿⣿
// ⠄⣰⡗⠹⣿⣄⠄⠄⠄⢀⣿⣿⣿⣿⣿⣿⠟⣅⣥⣿⣿⣿⣿⠿⠋⠄⠄⣾⡌⢠⣿⡿⠃
// ⠜⠋⢠⣷⢻⣿⣿⣶⣾⣿⣿⣿⣿⠿⣛⣥⣾⣿⠿⠟⠛⠉⠄⠄


#include "bits/stdc++.h"
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/pb_ds/assoc_container.hpp>

using namespace __gnu_pbds;
using namespace std;

#define endl "\n"
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef tree<int,null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> ordered_set;
typedef tree<int,null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update> multiordered_set;  //--set.lower_bound(value) ao inves de find

mt19937 rng((int) std::chrono::steady_clock::now().time_since_epoch().count());

const int mod = 1e9+7;
const ll inf = 1e18+5;

struct Seg{
    int n, m = 1;
    int neutral = -1e9;
    vector<int> tree;
    vector<int> lazy;
    Seg(vector<int> &arr) : n(arr.size()) {
        while(m <= n) m *= 2;
        m *= 2;
        tree.resize(m, neutral);
        lazy.resize(m, 0);
        for(int i = m/2, cnt = 0; i < m; i++, cnt++){
            if(cnt < n) tree[i] = arr[cnt];
            else tree[i] = 1e9;
        }
        for(int i = m/2-1; i > 0; i--) tree[i] = min(tree[2*i], tree[2*i+1]);
    }

    int join(int a, int b){
        return min(a, b);
    }

    void unlazy(int i){
        if(lazy[i]){
            tree[i] += lazy[i];
            if(i < m/2) lazy[2*i] += lazy[i];
            if(i < m/2) lazy[2*i+1] += lazy[i];
            lazy[i] = 0; 
        }
    }

    void upd(int node, int l, int r, int a, int b, int val){
        unlazy(node);
        if(a > r || b < l) return;
        if(l>=a && r<=b){
            lazy[node] += val;
            unlazy(node);
            return;
        }
        int md = (l+r)/2;
        upd(2*node, l, md, a, b, val);
        upd(2*node+1, md+1, r, a, b, val);
        tree[node] = join(tree[2*node], tree[2*node+1]);
    }

    int query(){
        unlazy(1);
        return tree[1];
    }
};

signed solve(){
    
    int n; cin >> n;
    string s; cin >> s;
    vector<int> arr(n, 0);
    int sum = 0;
    for(int i = 0; i < n; i++){
        if(i > 0) arr[i] = arr[i-1];
        if(s[i] == ')') arr[i]--;
        else arr[i]++;
    }
    sum = arr[n-1];
    Seg seg(arr);
    
    int q; cin >> q;

    while(q--){
        int k; cin >> k;

        if(k == 0){
            int x = seg.query();
            // cout << x << ' ';
            if(x >= 0 && sum == 0) cout << "YES\n";
            else cout << "NO\n";
        }

        else{
            // k--;
            if(s[k-1] == ')') {seg.upd(1, 1, seg.m/2, k, n, 2); sum += 2; s[k-1] = '(';}
            else {seg.upd(1, 1, seg.m/2, k, n, -2); sum -= 2; s[k-1] = ')';}
        }
    }


    return 0;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int t = 10;
    for(int i = 1; i <= t; i++){
        cout << "Test " << i << ":\n";
        solve();
    }    

    return 0;
}