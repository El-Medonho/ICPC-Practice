#include "bits/stdc++.h"

using namespace std;

typedef long long ll;
#define endl '\n'

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> v(n);
    for(int &i:v) cin >> i;

    vector<int> mapa(9);

    for(int i=0; i<9; i++){
        int nxt = (2*i)%9;
        mapa[nxt] = i;
    }

    for(int i:v) cout << mapa[i] << ' ';
    cout << endl;
    
    return 0;
}