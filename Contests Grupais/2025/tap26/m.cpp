#include "bits/stdc++.h"

using namespace std;

typedef long long ll;
#define endl '\n'

struct block{
    ll cap, used;
    int upd = 0;
    block() {
        cap = 0, used = 0; upd = 0;
    }
    block(ll c){
        cap = c, used = 0; upd = 0;
    }
    
};

// MUDAR AQUI PARA 500 ---------------------------------
const int lim = 500;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n,m; cin >> n >> m;

    vector<ll> cap(n), used(n, 0);
    for(ll &x: cap) cin >> x;

    vector<block> blocks((n+lim-1)/lim);

    reverse(cap.begin(), cap.end());

    for(int i = 0; i < n; i++) blocks[i/lim].cap += cap[i];

    while(m--){
        int op; cin >> op;
        // cout << m << endl;
        // for(int x: used) cout << x << ' ';
        // cout << endl;

        if(op == 1){
            ll b,v; cin >> b >> v;
            b = n-b;
            ll L = b/lim;
            if(blocks[L].upd){
                for(int i = L*lim; i < (L+1) * lim && i < n; i++) used[i] = (blocks[L].upd == 1) ? cap[i] : 0;
                blocks[L].upd = 0;
            }
            
            while(b/lim == L && b < n){
                if(cap[b] - used[b] >= v){
                    used[b] += v;
                    blocks[L].used += v;
                    v = 0;
                    break;
                }
                else {
                    v -= cap[b] - used[b];
                    blocks[L].used += cap[b] - used[b];
                    used[b] = cap[b]; 
                }
                b++;
            }
            
            if(v == 0) continue;
            L++;
            // cout << L << ' ' << blocks.size() << endl;
            while(L < blocks.size()){
                if(blocks[L].cap - blocks[L].used < v){
                    v -= blocks[L].cap - blocks[L].used;
                    blocks[L].upd = 1;
                    blocks[L].used = blocks[L].cap;
                    // cout << "oi" << endl;
                    L++;
                    continue;
                }
                else{
                    break;
                }
            }

            if(L == blocks.size()) continue;

            if(blocks[L].upd){
                for(int i = L*lim; i < (L+1) * lim && i < n; i++) used[i] = (blocks[L].upd == 1) ? cap[i] : 0;
                blocks[L].upd = 0;
            }

            b = L*lim;

            while(b/lim == L && b < n){
                if(cap[b] - used[b] >= v){
                    used[b] += v;
                    blocks[L].used += v;
                    v = 0;
                    break;
                }
                else {
                    v -= cap[b] - used[b];
                    blocks[L].used += cap[b] - used[b];
                    used[b] = cap[b]; 
                }
                b++;
            }

        } else {
            ll qtt = 0;

            int l,r; cin >> l >> r; l = n-l, r = n-r; swap(l, r);
            int L = l/lim, R = r/lim;

            if(blocks[L].upd){
                for(int i = L*lim; i < (L+1) * lim &&i < n; i++) used[i] = (blocks[L].upd == 1) ? cap[i] : 0;
                blocks[L].upd = 0;
            }

            if(blocks[R].upd){
                for(int i = R*lim; i < (R+1) * lim &&i < n; i++) used[i] = (blocks[R].upd == 1) ? cap[i] : 0;
                blocks[R].upd = 0;
            }

            while(l/lim == L && l <= r){
                qtt += used[l];
                // cout << l << ' ' << used[l] << endl;
                blocks[L].used -= used[l];
                used[l++] = 0;
            }

            while(r/lim == R && r >= l){
                qtt += used[r];
                blocks[R].used -= used[r];
                used[r--] = 0;
            }

            // cout << l << ' ' << r << ' ' << qtt << endl;

            L++; R--;
            while(L <= R){
                qtt += blocks[L].used;
                blocks[L].used = 0; blocks[L].upd = -1;
                L++;
            }

            cout << qtt << endl;
        }
    }


    return 0;
}