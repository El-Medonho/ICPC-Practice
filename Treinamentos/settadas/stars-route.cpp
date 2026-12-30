#include "bits/stdc++.h"

using namespace std;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n = 4;
    vector<int> p = {1, 1, 1, 2}; // custo de produção
    vector<int> h = {1, 1, 1, 1}; // custo de estoque
    vector<int> f = {20, 10, 45, 15}; // custo de setup de produção
    vector<int> d = {8, 5, 13, 4}; // demandas

    const int INF = 1e9;
    vector<int> dp(n+1, INF);
    vector<int> last(n+1, -1); 

    dp[0] = 0;

    for (int j = 0; j < n; j++) {
        for (int i = 0; i <= j; i++) {
            // calcula custo de produção de i para j 
            int tot = f[i];
            int cost = p[i];
            
            for (int k = i; k <= j; k++) {
                tot += cost * d[k];
                cost += h[k];
            }

            if (dp[i] + tot < dp[j+1]) {
                dp[j+1] = dp[i] + tot;
                last[j+1] = i+1;
            }
        }
    }

    cout << dp[n] << endl;

    vector<int> qtt(n, 0);
    int cc = n;
    
    while (cc > 0) {
        int nxt = last[cc];
        int total = 0;
        
        for (int k = nxt; k <= cc; k++) {
            total += d[k-1];
        }
        
        qtt[nxt-1] = total;
        cc = nxt - 1;
    }

    for (int i = 0; i < n; i++) {
        cout << i << ' ' << qtt[i] << endl;
    }

    return 0;
}