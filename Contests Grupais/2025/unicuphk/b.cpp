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
        sum += 2*c;
    } 

    vector<ll> ans(2*n, sum);
    vector<int> far(2*n, 0);

    vector<vector<vector<ll>>> dp(n, vector<vector<ll>>(2*n, vector<ll>(3, 0)));

    auto dfs = [&](auto&& self, int cc, int last) -> void {
        vector<tuple<int, int, int>> order(0); order.reserve(graph[cc].size());
        for(auto[j, cost]: graph[cc]){
            if(j == last) continue;
            self(self, j, cc);
            order.emplace_back(far[j], cost, j);
        }
        sort(order.begin(), order.end());

        int x = cc;
        for(auto[temp, cost, i]: order){
            for(int j = far[x]; j > -1; j--){
                for(int p = far[i]; p > -1; p--){
                    if(p == far[i]) {
                        dp[x][j+p][2] = max(dp[x][j+p+2][2], dp[x][j][2] + dp[i][p][0] + 2*cost);
                        ans[j+p+2] = min(ans[j+p+2], sum - dp[x][j+p+2][2]);
                        if(dp[x][j+p+2][2]) far[x] = max(far[x], j+p+1);
                    }
                    else {
                        dp[x][j+p+1][2] = max(dp[x][j+p+1][2], dp[x][j][1] + dp[i][p][1] + cost);
                        ans[j+p+1] = min(ans[j+p+1], sum - dp[x][j+p+1][2]);
                    }
                }
            }

            for(int j = far[x]; j > -1; j--){
                for(int p = far[i]; p > -1; p--){
                    if(p == far[i]) {
                        dp[x][j+p+2][1] = max(dp[x][j+p+2][1], dp[x][j][1] + dp[i][p][0] + 2*cost);
                        ans[j+p+2] = min(ans[j+p+2], sum - dp[x][j+p+2][1]);
                        if(dp[x][j+p+2][1]) far[x] = max(far[x], j+p+2);
                    }
                    else {
                        dp[x][j+p+1][1] = max(dp[x][j+p+1][1], dp[x][j][0] + dp[i][p][1] + cost);
                        ans[j+p+1] = min(ans[j+p+1], sum - dp[x][j+p+1][1]);
                        if(dp[x][j+p+1][1]) far[x] = max(far[x], j+p+1);
                    }
                }
            }

            for(int j = far[x]; j > -1; j--){
                int p = far[i];
                dp[x][j+p+2][0] = max(dp[x][j+p+2][0], dp[x][j][0] + dp[i][p][0]);
                ans[j+p+2] = min(ans[j+p+2], sum - dp[x][j+p+2][0]);
                if(dp[x][j+p+2][0]) far[x] = max(far[x], j+p+2);
            }
        }
    };

    dfs(dfs, 0, 0);

    for(int i = 0; i < n-1; i++) cout << ans[i] << ' ';
    cout << endl;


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