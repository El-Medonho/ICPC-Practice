#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

const int inf = 1e4;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n; cin >> n;

    vector<int> arr(n);

    for(int &i: arr) cin >> i;

    vector<vector<int>> dp(1<<n, vector<int>(1005, inf));

    dp[0][0] = 0;

    int ans = inf;

    for(int m = 0; m < (1<<n); m++){
        for(int i = 0; i < n; i++){
            if(m & (1<<i)) continue;

            for(int j = 0; j <= 1000; j++){
                if(dp[m][j] == inf) continue;
                dp[m^(1<<i)][abs(j-arr[i])] = min(dp[m^(1<<i)][abs(j-arr[i])], 
                max(abs(j-arr[i]), dp[m][j]));
                if(j+arr[i] <= 1000){
                    dp[m^(1<<i)][j+arr[i]] = min(dp[m^(1<<i)][j+arr[i]], 
                    max(j+arr[i], dp[m][j]));
                }
            }
        }
    }

    for(int i = 0; i <= 1000; i++) ans = min(ans, dp[(1<<n)-1][i]);

    cout << ans << endl;


    return 0;
}