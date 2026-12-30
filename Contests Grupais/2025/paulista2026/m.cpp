#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    string s,t; cin >> s >> t;
    int a,b; cin >> a >> b;
    int n = s.size(), m = t.size();

    if(a == 0 || b == 0){
        cout << "=\n";
        return 0;
    }

    for(int i = 0; i < min(s.size(), t.size()); i++){
        if(s[i] != t[i]){
            if(s[i] < t[i]){
                cout << '<' << endl;
            }
            else cout << '>' << endl;
            return 0;
        }
    }

    if((n<m && m%n == 0) || (n>m && n%m == 0) || n==m){
        bool ok = true;
        for(int i = 0; i < max(s.size(), t.size()); i++){
            if(s[i%s.size()] != t[i%t.size()]){
                ok = false;
                break;
            }
        }
        if(ok){
            cout << '=' << endl;
            return 0;
        }
    }

    int g = max(2*n, 2*m);

    string ss = "", tt = "";

    for(int i = 0; i < g; i++){
        ss += s[i%n]; tt += t[i%m];
    }

    if(ss < tt){
        cout << '<' << endl;
    }
    else cout << '>' << endl;

    return 0;
}