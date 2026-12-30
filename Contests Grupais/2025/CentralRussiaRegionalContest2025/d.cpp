#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;
typedef pair<int,int> pii;

void upd(int x, pii val, vector<pii> &bit){
    assert(x != 0);
    for(; x < bit.size(); x+=x&-x) bit[x]=max(val, bit[x]);
}

pair<int,int> sum(int x, vector<pii> &bit){
    pii ans = {-1, -1};
    for(; x; x -= x&-x) ans = max(ans, bit[x]);
    return ans;
}

signed solve(int TEST_CASE){

    int n; cin >> n;

    if(n < 3){
        cout << 0 << endl;
        return 0;
    }

    vector<int> arr(n);
    map<int,int> mp, ind;
    set<int> st;

    st.insert(1e9+5); st.insert(-1e9-5);

    for(int &i: arr){
        cin >> i;
        st.insert(i);
    }

    int N = 1;

    for(int i: st) mp[i] = N++;

    vector<pair<int,int>> memo(n, {-1, -1}), bit1(N, {0, -1}), bit2(N, {0, -1});

    pair<int,pii> ans = make_pair(0, make_pair(-1, -1));

    for(int i = 0; i < n; i++){
        // normal order
        
        int cc = mp[arr[i]];
        pii q1 = sum(cc-1, bit1);
        memo[i].first = q1.second;
        ans = max(ans, make_pair(q1.first+1, make_pair(i, 0)));
        upd(N-cc, make_pair(q1.first+1, i), bit2);
        // cout << q1.first << ' ';

        //reverse
        q1 = sum(N-cc-1, bit2);
        memo[i].second = q1.second;
        ans = max(ans, make_pair(q1.first+1, make_pair(i, 1)));
        upd(cc, make_pair(q1.first+1, i), bit1);
        // cout << q1.first << endl;

        // cout << memo[i].first << ' ' << memo[i].second << endl;
        // cout << endl;
    }

    // cout << ans.first << ' ' << ans.second.first << endl;

    if(ans.first < 3){
        cout << 0 << endl;
        return 0;
    }

    cout << ans.first << endl;
    int ci = ans.second.first, order = ans.second.second;
    vector<int> ss(0);
    while(ci != -1){
        ss.push_back(ci);
        if(order == 0) ci = memo[ci].first;
        else if(order == 1) ci = memo[ci].second;
        order++; order %= 2;
    }

    reverse(ss.begin(), ss.end());
    for(int i: ss) cout << i << ' ';
    cout << endl;


    return 0;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    for(int i = 1; i <= t; i++) solve(i);

    return 0;
}