#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;



signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int p, d;
    cin >> p >> d;

    vector<int> k(d);
    for(int& ki : k) cin >> ki;

    vector<int> stk(p);

    for(int ki : k) {
        for(int i = 0; i < ki; i++) {
            stk[i]++;
        }
        sort(stk.begin(), stk.begin()+ki);
    }

    cout << *max_element(stk.begin(), stk.end()) << '\n';

    return 0;
}