#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);
    int n, q;
    cin >> n >> q;

    vector<pair<int, int> > v(n);
    vector<int> nxt(n, -1);
    vector<pair<int, pair<int, int> > > vi(q);

    for(int i=0; i<n; i++){
        cin >> v[i].first >> v[i].second;
    }

    int lastPos=-1, lastColor=-1;
    for(int i=0; i<n; i++){
        if(lastPos == -1 && lastColor == -1) lastPos = i, lastColor = v[i].second;

        if(lastColor != v[i].second){
            for(int j=lastPos; j<i; j++) nxt[j] = i;
        }else{
            continue;
        }
        lastPos = i, lastColor = v[i].second;
    }

    for(int i=0; i<q; i++){
        cin >> vi[i].first >> vi[i].second.first;
        vi[i].second.second = i;
    }
    sort(vi.begin(), vi.end());
    reverse(vi.begin(), vi.end());
    int i=0, j=0;
    vector<int> ans(q, -1);
    while(i<n && j<q){
        if(vi[j].first >= v[i].first){
            if(vi[j].second.first != v[i].second){
                ans[vi[j].second.second] = i;
            }else{
                ans[vi[j].second.second] = nxt[i];
            }
            j++;
        }else{
            i++;
        }
    }
    for(int i:ans) cout << (i!=-1?i+1:i) << endl;
    return 0;
}