#include "bits/stdc++.h"

using namespace std;

typedef long long ll;
#define endl '\n'

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n,m; cin >> n >> m;

    set<int> st;

    vector<int> arr(n);
    for(int i = 0; i < n; i++){
        int x; cin >> x;
        arr[i] = x;
        st.insert(x);
    }

    map<int,int> mp;
    int N = 0;

    for(int x: st) mp[x] = N++;

    for(int &x: arr) x = mp[x];

    vector<int> s1(N+1), s2(N+1);

    for(int i = 0; i <= N; i++) s1[i] = i, s2[i] = i;

    for(int i = 0; i < n; i++){
        int x = arr[i];
        s1[x] = s1[x+1];
        // cout << x << ' ' << s1[x] << ' ';
    }
    // cout << endl;

    for(int i = n-1; i > -1; i--){
        int x = arr[i];
        s2[x] = s2[x+1];
        // cout << x << ' ' << s2[x] << ' ';
    }
    // cout << endl;

    int cnt = 0, cc = 0;
    while(cc != N) {cc = max(s1[cc], s2[cc]); cnt++;}

    // cout << N << endl;

    cout << st.size() << ' ' << cnt << endl;

    return 0;
}