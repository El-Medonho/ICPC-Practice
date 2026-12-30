#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

using pii = pair<int,int>;

int n, l;

ll dwr(int p0, int p1) {
    if(p0 <= p1) return p1 - p0;
    return l-p0 + p1;
}

ll dwl(int p0, int p1) {
    if(p1 <= p0) return p0-p1;
    return p0+l-p1;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);
    
    cin >> n >> l;

    vector<pii> pos(n);

    for(auto& [p0,p1] : pos) {
        cin >> p0;
        p0--;
    }
    for(auto& [p0,p1] : pos) {
        cin >> p1;
        p1--;
    }

    sort(pos.begin(), pos.end());

    ll total = 0;
    for(int i = 0; i < n; i++) {
        total += dwr(pos[(i-1+n) % n].second, pos[i].second);
    }

    if(n > 1 && total != l) {
        cout << "*\n";
        return 0;
    }

    ll ans = min(dwl(pos[0].first, pos[0].second), dwr(pos[0].first, pos[0].second));
    int left = pos[0].second;

    for(int i = 1; i < n; i++) {
        auto [p0,p1] = pos[i];
        if(dwr(left,p1) <= dwr(left,p0)) {
            ans = max(ans,dwl(p0,p1));
        }else {
            ans = max(ans,dwr(p0,p1));
        }
        left = p1;
    }

    cout << min(ans,ll(l)) << '\n';

    return 0;
}