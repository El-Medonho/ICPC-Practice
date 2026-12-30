#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;



signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n = 150; 
    cin >> n;

    vector<int> arr(n);
    for(int i = 0; i < n; i++) {
        cin >> arr[i];
        // arr[i] = 1;
    }

    int N = 1, cnt = 1;
    for(int i = 2; cnt < n; i++){
        N++;
        for(int j = 0; j < i && cnt < n; j++) cnt++;
    }
    
    int ans = 1;
    vector<int> repr(n, 0);
    vector<int> sz(n, 1);
    
    auto ff = [&](auto && self, int x) -> int {
        if(repr[x] == x) return x;
        return repr[x] = self(self, repr[x]);
    };
    
    auto uu = [&](int x, int y) -> void{
        if(x < 0 || y < 0) return;
        x = ff(ff, x), y = ff(ff, y);
        if(x == y || arr[x] != arr[y]) {
            // cout << x << ' ' << y << endl;
            return;}
        if(sz[x] > sz[y]) swap(x, y);
        sz[y] += sz[x];
        repr[x] = y;
        ans = max(ans, sz[y]);
    };
    
    auto get_ans = [&](int curr) {
        for(int i = 0; i < n; i++) {repr[i] = i; sz[i] = 1;}

        vector<deque<int>> build(N+3);
        build[0].push_back(1);
        cnt = 1;

        for(int i = 2; cnt < n; i++){
            int j = 0;
            for(; j < i && cnt < n; j++) {
                cnt++;
                if(curr & 1) build[j].push_back(cnt);
                else build[j].push_front(cnt);
            }
            for(; j < i; j++) {
                if(curr & 1) build[j].push_back(-1);
                else build[j].push_front(-1);
            }
            curr >>= 1;
        }

        vector<vector<int>> layers(N+3);
        for(int i = 0; i < N+2; i++){
            while(!build[i].empty()){
                layers[i].push_back(build[i].front()-1);
                build[i].pop_front();
            }
        }

        // for(int i = N+2; i > -1; i--){
        //     for(int j = layers[i].size()-1; j > -1; j--){
        //         cout << layers[i][j] << ' ';
        //     }
        //     cout << '\n';
        // }

        for(int i = 0; i < N+2; i++){
            for(int j = 0; j < layers[i].size(); j++){
                if(j > 0 && layers[i+1].size() > j-1) {
                    uu(layers[i][j], layers[i+1][j-1]);
                }  
                if(layers[i+1].size() > j) {
                    uu(layers[i][j], layers[i+1][j]);
                }  
                if(j+1 < layers[i].size()) {
                    uu(layers[i][j], layers[i][j+1]);
                }  
            }
        }
    };


    for(int i = 0; i < (1<<(N-1)); i++){
        get_ans(i);
    }


    cout << ans << '\n';
    

    return 0;
}