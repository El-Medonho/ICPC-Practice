#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

struct Ledge {
    ll x;
    ll y;
    int has_rod;
    int i;
};

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    ll n, h, k;
    cin >> n >> h >> k;

    vector<Ledge> ledges(n);
    for(int i = 0; i < n; i++) {
        auto& [x,y,has_rod,j] = ledges[i];
        cin >> x >> y >> has_rod;
        j = i;
    }

    auto dist2 = [&](Ledge a, Ledge b) {
        auto [xi,yi,hri,i] = a;
        auto [xj,yj,hrj,j] = b;
        return abs(xi-xj)*abs(xi-xj) + abs(yi-yj)*abs(yi-yj);
    };

    int a, b;
    cin >> a >> b;
    
    queue<Ledge> q;
    vector<ll> best(n, LONG_LONG_MAX);
    ll ans = (b == 0) ? 0 : LONG_LONG_MAX;

    for(int i = 0; i < n; i++) {
        auto [x,y,has_rod,j] = ledges[i];
        if(x == a && b == y) {
            q.push(ledges[i]);
            best[i] = 0;
        }
    }

    while(!q.empty()) {
        auto [x,y,has_rod,i] = q.front();
        q.pop();

        for(int j = 0; j < n; j++) {
            if(best[j] != LONG_LONG_MAX) continue;
            if(ledges[j].has_rod && dist2(ledges[i],ledges[j]) <= k*k || 
               has_rod && dist2(ledges[i],ledges[j]) <= h*h) {
                q.push(ledges[j]);
                best[j] = best[i]+1;
            }
        }
    }

    for(int i = 0; i < n; i++) {
        auto[x,y,has_rod,j] = ledges[i];
        if(best[i] == LONG_LONG_MAX) continue;

        if(y == 0) {
            ans = min(ans,best[i]);
        }else if(has_rod && dist2(ledges[i],{x, 0, -1, -1}) <= h*h) {
            ans = min(ans,best[i]+1);
        }
    }

    if(ans != LONG_LONG_MAX) cout << ans << '\n';
    else cout << "-1\n";

    return 0;
}