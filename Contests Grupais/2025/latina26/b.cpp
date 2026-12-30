#include "bits/stdc++.h"

using namespace std;

// #define endl '\n'
typedef long long ll;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

uniform_int_distribution<int> uid(1, 100000);

vector<int> gerador(int n){
    vector<int> arr(n);
    for(int i = 0; i < n; i++) arr[i] = uid(rng);
    return arr;
}

bool checker(int k, vector<int> &arr) {
    bool ok = true;
    if(k > 100000) ok = false;
    for(int i = 1; i < arr.size(); i++) if(arr[i] < arr[i-1]) ok = false;
    // if(!ok) cout << "not ok " << k << endl;
    // else cout << "ok " << k << endl;
    assert(ok == true);
    return true;
}

signed solve(){

    int n;
    cin >> n;
    // n = 5000;
    
    vector<int> arr(n);
    for(int &i: arr) cin >> i;
    // arr = gerador(n);

    int k = 0;
    vector<pair<int,int>> ans(0);
    set<pair<int,int>> st;

    for(int i = 0; i < n; i++) st.insert(make_pair(arr[i], i));

    for(int i = 0; i < n; i++){
        while((*st.begin()).second != i){
            int tg = (*st.begin()).second;

            ans.emplace_back(i, tg);
            int sum = arr[i] + arr[tg];
            st.erase(make_pair(arr[i], i)); st.erase(make_pair(arr[tg], tg));
            arr[i] = sum/2, arr[tg] = (sum+1)/2;
            st.emplace(arr[i], i); st.emplace(arr[tg], tg);
        } st.erase(make_pair(arr[i], i));
    }

    // checker(ans.size(), arr);

    cout << ans.size() << '\n';
    for(auto[x, y]: ans) cout << x+1 << ' ' << y+1 << '\n';

    return 0;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int t = 1;
    // t = 50000;

    while(t--){
        solve();
    }
    

    return 0;
}