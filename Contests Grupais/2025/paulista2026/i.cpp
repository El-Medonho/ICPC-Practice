#include "bits/stdc++.h"

using namespace std;

typedef long long ll;

vector<string> ans;
set<char> good = {'1','9'};

void generate(int i, string& curr, int size, char first_cant, vector<string>& results) {
    if(i <= size) {
        results.push_back(curr);
    }
    if(i == size) {
        return;
    }
    
    for(char c : {'1','9'}) {
        if(i == 0 && first_cant == c) continue;
        curr.push_back(c);
        generate(i+1,curr,size,first_cant,results);
        curr.pop_back();
    }
}

void build(string& s, string& curr, int i) {
    //cout << i << endl;
    if(i == s.size()) {
        if(curr.size() == 11) ans.push_back(curr);
        return;
    }
    
    curr.push_back(s[i]);
    //cout << curr.size() << ' ' << s.size()-i-1 << endl;
    assert(curr.size()+(s.size()-i-1) <= 11);
    
    vector<string> seq;
    string temp = "";
    if(s[i] == '1') generate(0,temp,11-curr.size()-(s.size()-i-1),'1',seq);
    else if(s[i] == '9' && i != 2) generate(0,temp,11-curr.size()-(s.size()-i-1),'9',seq);
    else generate(0,temp,11-curr.size()-(s.size()-i-1),'x',seq);
    
    for(string& addition : seq) {
        curr += addition;
         assert(curr.size()+(s.size()-i-1) <= 11);
        build(s, curr, i+1);
        curr.erase(curr.end()-addition.size(), curr.end());
    }
    
    curr.pop_back();
}

void solve(string s, string pref) {
    //DDD
    if(s[0] != '1') {
        s = "1" + s;
    }
    if(s.size() < 2 || s[1] != pref[1]) {
        if(!good.count(pref[1])) return;
        s.insert(s.begin()+1, pref[1]);
    }
    
    //9
    if(s.size() < 3 || s[2] != '9') {
        s.insert(s.begin()+2, '9');
    }
    
    if(s.size() > 11) return;
    
    string ans = s.substr(0,2);
    build(s, ans, 2);
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    string s;
    cin >> s;

    solve(s,"11");
    solve(s,"19");
    for(int i = 2; i <= 8; i++) {
        solve(s,"1" + to_string(i));
    }

    sort(ans.begin(), ans.end());
    ans.erase(unique(ans.begin(), ans.end()), ans.end());

    cout << ans.size() << '\n';
    for(string& si : ans) cout << si << '\n';

    return 0;
}