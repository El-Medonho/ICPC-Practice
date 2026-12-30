#include "bits/stdc++.h"

using namespace std;

typedef long long ll;
#define endl '\n'

bool is_vowel(char c) {return (c == 'A') || (c == 'E') || (c == 'I') || (c == 'O') || (c == 'U');}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    string s; cin >> s;
    int n = s.size();

    int cnt = 0;
    string ans = "";

    int l = -1; char cl = 'P';

    for(int i = 0; i < n; i++){
        ans += s[i];
        if(i < n-4 && is_vowel(s[i]) && is_vowel(s[i+4]) && s[i] == s[i+4] && s.substr(i+1, 3) == "GAS") {
            if(l == i-4 && cl == s[i]){
                l = i;
                continue;
            }
            cnt++;
            // i += 4;
            continue;
        }
        // cout << i << endl;
    } 

    if(cnt == 0) cout << "-\n";
    else if(cnt == 1) cout << ans << endl;
    else cout << "+\n";


    return 0;
}