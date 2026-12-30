#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

const int mxn = 5e2+5;

int n;
ll dp[mxn][mxn], val[mxn][mxn][mxn];
int v[mxn];

ll solve(int l, int r){
    if(l>=r) return 0;
    ll &ans = dp[l][r];
    if(ans!=-1) return ans;

    for(int i=l; i<=r; i++){
        ans = max(ans, solve(l, i-1) + solve(i+1, r) + val[l][r][i]);
    }

    return ans;
}


signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);
    cin >> n;
    for(int i=0; i<n; i++){
        cin >> v[i];
    }
    vector<int> real, point(n);
    for(int l=0; l<n; l++){
        for(int r=l+1; r<n; r++){
            real.clear();
            for(int i=0; i<n; i++){
                point[i]=0;
                if(v[i]>=l && v[i]<=r) real.push_back(v[i]);
            }
            for(int i=0; i<(int)real.size()-1;i++){
                int a = min(real[i], real[i+1]);
                int b = max(real[i], real[i+1]);

                if(i<(int)real.size()-2){
                    int a = min(real[i], real[i+2]);
                    int b = max(real[i], real[i+2]);
                    if(real[i+1]>a && real[i+1]<b) point[real[i+1]]++;
                }

                val[l][r][a+1]++;
                val[l][r][b]--;
            }
            for(int i=1; i<n; i++) val[l][r][i]+=val[l][r][i-1];
            for(int i=0; i<n; i++) val[l][r][i]+=point[i];
        }
    }
    for(int l=0; l<n; l++){
        for(int r=l+1; r<n; r++){
            dp[l][r]=-1;
        }
    }
    cout << solve(0, n-1) << endl;
    return 0;
}