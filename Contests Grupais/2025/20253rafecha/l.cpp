#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n; cin >> n;
    vector<int> v(n);

    {
        string s; cin >> s;
        for(int i = 0; i < n; i++){
            if(s[i] == ')') v[i] = -1;
            else v[i] = 1;
        }
    }

    vector<vector<int>> graph(n);

    for(int i = 1; i < n; i++){
        int a,b; cin >> a >> b; a--; b--;
        graph[a].push_back(b);
        graph[b].push_back(a);
    }

    vector<vector<int>> s(n, vector<int>(1, 0));
    vector<vector<int>> si = s;
    vector<int> repr(n, 0), repri(n, 0);

    ll ans = 0;

    for(int i = 0; i < n; i++){
        repr[i] = i;
        repri[i] = i;
    }

    auto dfs = [&](auto&& self, int cc, int last) -> void {
        pair<int,int> mx(0, cc), mxi(0, cc);

        for(int j: graph[cc]){
            if(j == last) continue;
            self(self, j, cc);
            mx = max(mx, {s[repr[j]].size(), repr[j]});
            mxi = max(mxi, {si[repri[j]].size(), repri[j]});
        }
        repr[cc] = mx.second;
        repri[cc] = mxi.second;

        int a = mx.second, b = mxi.second;

        if(a != b){
            
        }
        
        if(v[cc] == 1){
            s[repr[cc]].push_back(0);
            s[repr[cc]][s[repr[cc]].size()-2]++;
            if(si[repri[cc]].size() == 1) si[repri[cc]][0] = 0;
            else si[repri[cc]].pop_back();
        } else {
            si[repri[cc]].push_back(0);
            si[repri[cc]][si[repri[cc]].size()-2]++;
            if(s[repr[cc]].size() == 1) s[repr[cc]][0] = 0;
            else s[repr[cc]].pop_back();
        }

        for(int j: graph[cc]){
            if(j == last || repr[j] == repr[cc]) continue;
            for(int i = 0; i < s[repr[i]].size(); i++){
                int ind = s[repr[cc]].size() - (s[repr[j]].size() - i);
                s[repr[cc]][ind] += s[repr[j]][i];
            }
        }
        
        for(int j: graph[cc]){
            if(j == last || repri[j] == repri[cc]) continue;
            for(int i = 0; i < si[repri[i]].size(); i++){
                int ind = si[repri[cc]].size() - (si[repri[j]].size() - i);
                si[repri[cc]][ind] += si[repri[j]][i];
            }
        }
        
        // merge answers
        for(int j: graph[cc]) {
            if(j == last) continue;
            int ind, indi;
            if(repr[j] != repr[cc]){
                for(int c = 0, i = s[repr[j]].size()-1; i > -1 && c < si[repri[cc]].size(); i--, c++){
                    ans += s[repr[j]][i] * si[repri[cc]][si[repri[cc]].size()-1-c];
                }
            }
            if(repri[j] != repri[cc]){
                for(int c = 0, i = si[repri[j]].size()-1; i > -1 && c < s[repr[cc]].size(); i--, c++){
                    ans += si[repri[j]][i] * s[repr[cc]][s[repr[cc]].size()-1-c];
                }
            }
        }


        cout << cc << ":\n";
        for(int i = 0; i < s[repr[cc]].size(); i++) cout << s[repr[cc]][i] << ' ';
        cout << endl;
        for(int i = 0; i < si[repri[cc]].size(); i++) cout << si[repri[cc]][i] << ' ';
        cout << endl;

        ans += s[repr[cc]][s[repr[cc]].size()-1];
        ans += si[repri[cc]][si[repri[cc]].size()-1];
    };

    dfs(dfs, 0, 0);
    
    cout << endl;
    // cout << repri[0] << endl;
    
    cout << ans << endl;

    return 0;
}