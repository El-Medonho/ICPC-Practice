#include "bits/stdc++.h"

using namespace std;

typedef long long ll;
#define endl '\n'

const int mxn = 1e5+5;

int n;
int a[mxn], b[mxn], dp[mxn][2][2][2];

int solve(int i, int who, int pass, int num, int temq){
    cout << i << ' ' << who << ' ' << pass << ' ' << num << ' ' << temq << endl;
    if(i>n){
        if(temq){
            return (!who?-1e9 : 1e9);
        }else{
            return num;
        }
    }
    if(pass == 2) return num;

    // int &ans = dp[i][who][pass][temq];
    // if(ans != -1) return ans;
    int ans;

    if(!who){
        if(temq){
            ans = max({solve(i+1, who, 0, num, 1), solve(i+1, !who, 0, max(num, a[i]), 0)});
        }else{
            ans = max({solve(i, !who, pass+1, num, 0), solve(i+1, who, 0, num, 1), solve(i+1, !who, 0, max(num, a[i]), 0)});
        }
    }else{
        if(temq){
            ans = min({solve(i+1, who, 0, num, 1), solve(i+1, !who, 0, min(num, b[i]), 0)});
        }else{
            ans = min({solve(i, !who, pass+1, num, 0), solve(i+1, who, 0, num, 1), solve(i+1, !who, 0, min(num, b[i]), 0)});
        } 
    }

    return ans;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);
    cin >> n;

    for(int i=1; i<=n; i++) cin >> a[i];
    for(int i=1; i<=n; i++) cin >> b[i];

    for(int i=1; i<=1e5; i++){
        for(int j=0; j<2; j++){
            for(int k=0; k<2; k++){
                for(int z=0; z<2; z++) dp[i][j][k][z] = -1;
            }
        }
    }
    cout << solve(1, 0, 0, 0, 0) << endl;
    return 0;
}