#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n, m, k, i, t;
    cin >> n >> m >> k >> i >> t;

    vector<vector<char> > ma(n, vector<char>(m, '-'));

    ma[0][0] = 'K';
    ma[0][1] = 'I';
    ma[0][2] = 'T';
    k--, i--, t--;

    if(t) ma[1][1] = 'T', t--;
    else if(k) ma[1][1] = 'K', k--;

    for(int j=0; j<m; j++){
        for(int i=0; i<n; i++){
            if(ma[i][j] == '-'){
                if(k) ma[i][j] = 'K', k--;
                else if(t) ma[i][j] = 'T', t--;
                else ma[i][j] = 'I';
            }
        }
    }

    for(int i=0; i<n; i++){
        for(int j=0; j<m; j++) cout << ma[i][j];
        cout << endl;
    }

    return 0;
}