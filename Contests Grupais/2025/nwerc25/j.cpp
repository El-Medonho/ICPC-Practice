#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n,k,q; cin >> n >> k >> q;

    vector<pair<tuple<int,int,int>, int>> arr(q);
    set<int> st;

    for(int i = 0; i < q; i++){
        int p, l, r; cin >> p >> l >> r; p--;
        st.insert(l); st.insert(r);
        arr[i] = {{l, r, p}, i};
    }

    map<int,int> mp;
    int N = 1;
    for(int x: st) mp[x] = N++;

    vector<int> bit(N+5, 0);

    auto upd = [&](int x, int val) -> void{
        for(; x < N+5; x += x&-x) bit[x] += val;
    };

    auto sum = [&](int x) -> int{
        int sum = 0;
        for(; x; x -= x&-x) sum += bit[x];
        return sum;
    };

    upd(1, k);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    sort(arr.begin(), arr.end());

    int in = n;

    vector<pair<int,int>> last(n, {0, -1});
    string ans(q, '0');


    for(int i = 0; i < q; i++){
        auto[l, r, p] = arr[i].first;
        
        int ind = arr[i].second;
        
        while(!pq.empty() && pq.top().first <= l){
            auto[rr, pp] = pq.top(); pq.pop();
            // cout << "check out: " << rr << ' ' << pp << ' ' << in << endl;
            
            if(in == 0) {
                upd(last[pp].first, -1);
                upd(mp[rr], 1);
                ans[last[pp].second] = '1';
            }
            in++;
        }
        // cout << "check in: " << l << ' ' << p << ' ' << in << endl;

        last[p] = {mp[l], ind};
        pq.emplace(r, p);
        in--;
    }

    while(!pq.empty()){
        auto[rr, pp] = pq.top(); pq.pop();
        // cout << "check out: " << rr << ' ' << pp << ' ' << in << endl;

        if(in == 0) {
            upd(last[pp].first, -1);
            upd(mp[rr], 1);
            ans[last[pp].second] = '1';
        }
        in++;
    }

    for(int i = 1; i < N+5; i++){
        if(sum(i) < 0) {
            cout << "impossible\n";
            return 0;
        }
    }

    cout << ans << endl;

    return 0;
}