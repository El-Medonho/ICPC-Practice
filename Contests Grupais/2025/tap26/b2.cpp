#include "bits/stdc++.h"

using namespace std;

typedef long long ll;
#define endl '\n'

bool is_vowel(char c) {return (c == 'A') || (c == 'E') || (c == 'I') || (c == 'O') || (c == 'U');}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    string s; cin >> s;
    int n = s.size();

    set<string> st;
    
    for(int i = 0; i < n; i++){
        if(i < n-4 && is_vowel(s[i]) && is_vowel(s[i+4]) && s[i] == s[i+4] && s.substr(i+1, 3) == "GAS") {
            string ans = "";
            ans += s.substr(0, i); ans += s[i];
            ans += s.substr(i+5, n-i-5);
            st.insert(ans);
        }
    }

    if(st.size() == 0) cout << "-\n";
    else if(st.size() == 1) cout << (*st.begin()) << endl;
    else cout << "+\n";


    return 0;
}