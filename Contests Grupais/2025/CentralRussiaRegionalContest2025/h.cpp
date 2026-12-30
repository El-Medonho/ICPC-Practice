#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed solve(int TEST_CASE){

    string s; cin >> s;
    int cnt = 0;
    char l = ':';

    for(char &c: s){
        if(c != ':' && l == ':') {
            cnt++;
        }
        if(c-'A' >= 0 && c-'A' < 26) c = c-'A'+'a';
        l = c;
    }

    
    string ans = "";
    int missing = 8-cnt;
    // cout << missing << endl;
    bool ok = false;
    cnt = 0;
    l = '-';

    for(char c: s){
        if(c == ':' && l == ':' && !ok){
            for(int i = 0; i < missing; i++) ans += "0000:";
            // cout << ans << endl;
            cnt = 0;
            l = ':';
            ok = true;
            continue;
        }
        if(c == ':' && cnt != 4 && cnt > 0){

            string ss = "";
            for(int i = 0; i < cnt; i++){
                ss += ans.back(); ans.pop_back();
            }
            reverse(ss.begin(), ss.end());
            for(int i = cnt; i < 4; i++) ans += '0';
            ans += ss;
        }
        if(c == ':'){
            cnt = 0;
        } else cnt++;
        ans += c;
        l = c;
    }

    if(cnt != 4 && cnt > 0){
        string ss = "";
        for(int i = 0; i < cnt; i++){
            ss += ans.back(); ans.pop_back();
        }
        reverse(ss.begin(), ss.end());
        for(int i = cnt; i < 4; i++) ans += '0';
        ans += ss;
    }

    if(ans[0] == ':') ans.erase(ans.begin());
    if(ans.back() == ':') ans.pop_back();

    cout << ans << endl;

    return 0;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    for(int i = 1; i <= t; i++) solve(i);

    return 0;
}