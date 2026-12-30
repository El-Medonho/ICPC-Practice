#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed solve(int TEST_CASE){

    ll n; cin >> n;

    vector<int> arr(62, 0);
    set<int> st;

    cout << "YES\n";

    if(n == 0){
        cout << 1 << ' ' << 1 << endl;
        return 0;
    }

    if(n == 1){
        cout << 2 << ' ' << 3 << endl;
        return 0;
    }

    int cnt = 0;

    for(int i = 0; i < 61; i++){
        if(n & (1LL<<i)){
            arr[i] = 1;
            st.insert(i);
            cnt++;
        } else arr[i] = -1;
    }

    if(cnt > 1){
        ll a = 0, b = 0;
        a = 1LL<<(*st.begin());

        for(int i = (*st.begin())+1; i < 61; i++){
            if(arr[i] == 1) b += (1LL<<i);
        }

        cout << a << ' ' << b << endl;
        return 0;
    }

    assert(st.empty() == false);

    ll a = 1LL<<(*st.begin()), b = 0;
    a++, b++;

    cout << a << ' ' << b << endl;

    return 0;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    for(int i = 1; i <= t; i++) solve(i);

    return 0;
}