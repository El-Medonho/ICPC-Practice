#include "bits/stdc++.h"

using namespace std;

// #define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    vector<int> og = {500, 200, 100, 50, 20, 10, 5, 2, 1};

    for(int n = 1; n < 10000; n++){
        // cin >> n;
    
        int cc = n;
    
        bool ok = false;
        for(int x: og){
            if(n / x % 2 == 1 && ((n/2)%x > n%x || n/2 < x)){
                ok = true;
                break;
                vector<int> ans(0);
                while(n >= x) {
                    ans.push_back(x);
                    n -= x;
                }
                for(int xx: og){
                    while(n >= xx) {
                        ans.push_back(xx);
                        n -= xx;
                    }
                }
    
                cout << ans.size() << endl;
                for(int x: ans) cout << x <<  ' ';
                cout << endl;
            }
        }
    
        if(!ok) cout << n << "splittable" << endl;
    }

    return 0;
}