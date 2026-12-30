#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    // int n; cin >> n;
    string s; cin >> s;

    int cnt = 0;

    while(s.size()){
        if(cnt == 0){
            if(s.size() >= 2 && s[s.size()-2] == '-'){
                s.pop_back();
                s.pop_back();
                cnt++;
                continue;
            }
        }
        else{
            if(s.size() >= 2 && s[s.size()-2] == '-' && s.back() == '-'){
                cnt++;
                s.pop_back();
                s.pop_back();
                continue;
            }
            if(s.size() >= 3 && s[s.size()-3] == '-' && s.back() == 'u' && s[s.size()-2] == 'u'){
                cnt++;
                s.pop_back();
                s.pop_back();
                s.pop_back();
                continue;
            }
        }

        break;
    }

    if(!s.empty() || cnt != 6) {
        cout << "no" << endl;
    } else cout << "yes" << endl;




    return 0;
}