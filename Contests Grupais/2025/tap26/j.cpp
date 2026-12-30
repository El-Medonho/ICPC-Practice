#include "bits/stdc++.h"

using namespace std;

typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    string s;
    cin >> s;

    while(true) {
        int played = false;

        for(int i = 0; i < int(s.size())-2; i++) {
            string bla = s.substr(i,3);
            sort(bla.begin(), bla.end());
            if(bla == "APT") {
                s.erase(s.begin()+i, s.begin()+i+3);
                played = true;
                break;
            }                   
        }

        if(!played) {
            break;
        }
    }

    cout << (s.empty() ? "S" : "N") << '\n';

    return 0;
}