#include "bits/stdc++.h"

using namespace std;

typedef long long ll;
#define endl '\n'

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    if(k == 1 || n == 2 && k % 2 == 1) {
        cout << "S\n";
    }else {
        cout << "N\n";
    }
    
    return 0;
}