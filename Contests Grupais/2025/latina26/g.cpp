#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

const int lim = 100;

const int want = 10;

unordered_map<int, int> dp[lim+1][lim+1];

int solve(int c, int a, int soma){
    if(c>lim || a>lim) return 1e9;
    if(soma > want) return 1e9;
    if(soma == want) return dp[c][a][soma] = 0;

    if(dp[c][a][soma]!=0) return dp[c][a][soma];
    
    int poemc = solve(c+1, a, soma);
    int poema = c ? solve(c, a+c, soma) : 1e9;
    int poemt = a ? solve(c, a, soma+a) : 1e9;
    return dp[c][a][soma] = 1 + min({poemc, poema, poemt});
}

string resp = "";

void recap(int c, int a, int soma){
    if(c>lim || a>lim) return;
    if(soma > want) return;
    if(soma == want) return;
    
    int poemc = dp[c+1][a][soma];
    int poema = c ? dp[c][a+c][soma] : 1e9;
    int poemt = a ? dp[c][a][soma+a] : 1e9;

    if(dp[c][a][soma] == 1 + poemt){
        resp.push_back('T');
        recap(c, a, soma+a);
        return;
    }

     if(dp[c][a][soma] == 1 + poemc){
        resp.push_back('C');
        recap(c+1, a, soma);
        return;
    }

    if(dp[c][a][soma] == 1 + poema){
        resp.push_back('A');
        recap(c, a+c, soma);
        return;
    }
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    cout << solve(0, 0, 0) << endl;
    
    recap(0, 0, 0);

    cout << resp << endl;
    return 0;
}