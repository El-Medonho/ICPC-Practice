#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

vector<int> v = {1, 2, 5, 10, 20, 50, 100, 200, 500};

const int mxn = 5e3;

int dp[mxn][mxn];

int solve(int n, int total, int a){
    if(total < 0) return 0;
    if(total == 0){
        if(n-a == a) return 1;
        return 0;
    }
    if(dp[total][a]!=-1) return dp[total][a];

    int menor = 1;
    for(int i=0; i<(int)v.size(); i++){
        menor = min(menor, max(solve(n, total - v[i], a + v[i]), solve(n, total-v[i], a)));
    }

    return dp[total][a] = menor;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);
    int n;
    cin >> n;

    for(int i=0; i<=n; i++){
        for(int j=0; j<=n; j++) dp[i][j] = -1;
    }

    cout << solve(n, n, 0) << endl;

    return 0;
}