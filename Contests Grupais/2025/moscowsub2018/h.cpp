#include "bits/stdc++.h"

using namespace std;

typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> perm(100000);
    vector<int> cnt(n+1);

    for(int i = 1; i <= n; i++) {
        int j = -1;
        int pos = -1;
        int max_dist = -1e9;
        while(!(pos != -1 && j+i+1 > max_dist)) {
            j++;

            if(j+i > max_dist) {
                cnt[i] += 1;
                max_dist = cnt[i]*cnt[i];
            }

            if(perm[j] == 0) {
                pos = j;
            }
        }
        perm[pos] = i;
    }

    reverse(perm.begin(),perm.end());

    // cout << "cnt: ";
    // for(int x : cnt) cout << x << ' ';
    // cout << '\n';

    vector<int> ans;

    for(int i = 1; i <= n; i++) {
        ans.insert(ans.end(), cnt[i]-1, i);
    }
    for(int x : perm) {
        if(x != 0) ans.push_back(x);
    }

    cout << ans.size() << '\n';

    for(int x : ans) cout << x << ' ';
    cout << '\n';

    return 0;
}