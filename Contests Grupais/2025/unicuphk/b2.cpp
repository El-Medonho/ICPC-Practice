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

using namespace std;

#define endl '\n'

typedef long long ll;

signed solve(){

    int n; cin >> n;

    vector<vector<pair<int, ll>>> graph(n);
    ll sum = 0;
    for(int i = 1; i < n; i++){
        int a,b,c; cin >> a >> b >> c; a--; b--;
        graph[a].emplace_back(b, c);
        graph[b].emplace_back(a, c);
        sum += c;
    } 

    vector<ll> ans(2*n, sum), far(2*n, 0);

    vector<vector<vector<ll>>> dp(n, vector<vector<ll>>(2*n, vector<ll>(3, 0)));

    auto dfs = [&](auto&& self, int cc, int last) -> void {
        vector<tuple<int, int, int>> order(0); order.reserve(graph[cc].size());
        for(auto[j, cost]: graph[cc]){
            self(self, j, cc);
            order.emplace_back(far[j], cost, j);
        }
        sort(order.begin(), order.end());


        for(auto[temp, cost, j]: order){
            for(int j = far[x]; j > -1; j--){
                for(int p = far[i]; p > -1; p--){
                    dp[x][j+p][2] = max(dp[x][j+p][2], max(dp[x][j][1] + dp[i][p][1] + cost, dp[x][j][2] + dp[i][p][0] + 2*cost));
                    ans[j+p] = min(ans[j+p], sum - dp[x][j+p][2]);
                    if(dp[x][j+p][2]) far[x] = max(far[x], j+p);
                }
            }

            for(int j = far[x]; j > -1; j--){
                for(int p = far[i]; p > -1; p--){
                    dp[x][j+p][1] = max(dp[x][j+p][1], max(dp[x][j][0] + dp[i][p][1] + cost, dp[x][j][1] + dp[i][p][0] + 2*cost));
                    ans[j+p] = min(ans[j+p], sum - dp[x][j+p][1]);
                    if(dp[x][j+p][1]) far[x] = max(far[x], j+p);
                }
            }
        }
    }


    return 0;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int t; cin >> t;
    while(t--){
        solve();
    }

    return 0;
}