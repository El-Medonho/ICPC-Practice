#include <bits/stdc++.h>
 
using namespace std;

#define f first
#define s second
#define pb push_back
#define endl '\n'
#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()
typedef long long ll;
typedef pair<int, int> pii;
typedef pair<pii, int> pip;
typedef unsigned long long ull;
const int mxn = 1e5+2;
const int mxm = 1e5+5;
const int MOD = 1e9+7;
const int INF = 0x3f3f3f3f;
const ll INFL = 0x3f3f3f3f3f3f3f3f;

// Returns -1 if a < b, 0 if a = b and 1 if a > b.
int cmp_double(double a, double b = 0, double eps = 1e-9) {
    return a + eps > b ? b + eps > a ? 0 : 1 : -1;
}

int n, m;
string s, t;
ll dp[mxn][62][2];

ll solve(int i, int j, int foi){
    if((i == n && j<m)) return 0;
    if(j == m) return 1;
    ll &ans = dp[i][j][foi];
    if(ans != -1) return ans;

    // cout << i << ' ' << j << ' ' << foi << endl;
    ans = 0;
    if(s[i] == t[j]){
        ans = (ans + solve(i+1, j+1, foi)%MOD)%MOD;
        ans = (ans + solve(i+1, j, foi)%MOD)%MOD;
        if(!foi){
            ans = (ans + (25 * solve(i+1, j, 1)%MOD)%MOD)%MOD;
        }
    }else{
        ans = (ans + solve(i+1, j, foi)%MOD)%MOD;
        if(!foi){
            ans = (ans + solve(i+1, j+1, 1)%MOD)%MOD;
            ans = (ans + (25 * solve(i+1, j, 1)%MOD)%MOD)%MOD;
        }
    }
    return ans;
}

ll solve2(int i, int j, int foi){
    if((i == n && j<m)) return 0;
    if(j == m) return 1;
    ll &ans = dp[i][j][foi];
    if(ans != -1) return ans;

    // cout << i << ' ' << j << ' ' << foi << endl;
    ans = 0;
    if(s[i] == t[j]){
        // cout << "oi" << endl;
        ans = (ans + solve2(i+1, j+1, foi));
        ans = (ans + solve2(i+1, j, foi));
        if(!foi){
            ans = (ans + (25 * solve2(i+1, j, 1)));
        }
    }else{
        ans = (ans + solve2(i+1, j, foi));
        if(!foi){
            ans = (ans + solve2(i+1, j+1, 1));
            ans = (ans + (25 * solve2(i+1, j, 1)));
        }
    }
    return ans;
}

signed cases(){
    cin >> n >> m;
    cin >> s >> t;

    for(int i=0; i<n; i++){
        for(int j=0; j<m; j++){
            for(int k=0; k<2; k++) dp[i][j][k] = -1;
        }
    }
    cout << solve(0, 0, 0) << endl;

    return 0;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);
    int t=1;

    //cin >> t;

    for(int i=1; i<=t; i++){
        //cout << "Case #" << i << ": ";
        cases();
    }
    return 0;
}