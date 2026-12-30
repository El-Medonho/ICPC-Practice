#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;



signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n; cin >> n;
    map<int,int> qtt;

    for(int i = 0; i < n; i++){
        int x; cin >> x;
        qtt[x]++;
    }

    int odd = 0;
    for(auto[a, b]: qtt){
        if(b%2) odd++;
    }

    if(odd <= 1) {
        cout << "E\n";
        return 0;
    } 

    if(n % 2 == 0) {
        cout << "F\n";
    } else cout << "S\n";


    

    return 0;
}