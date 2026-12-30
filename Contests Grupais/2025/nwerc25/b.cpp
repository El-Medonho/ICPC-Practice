#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;


signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    vector<int> og = {500, 200, 100, 50, 20, 10, 5, 2, 1};

    int n; cin >> n;

    int cc = n;

    if(n % 2 == 1){
        cout << n << endl;
        for(int i = 0; i < n; i++) cout << 1 << ' ';
        cout << endl;
        return 0;
    }

    for(int x: og){
        if(n / x % 2 == 1 && (n/2 < x)){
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
            return 0;
        }
    }

    for(int x: og){
        if(n / x % 2 == 1 && ((n/2)%x%2==1 || (n/2)%x > n%x || n/2 < x)){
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
            return 0;
        }
    }

    if(n % 1000 >= 200 && n % 1000 < 300) {
        vector<int> ans(0);
        ans.push_back(200); n -= 200;

        for(int xx: og){
            while(n >= xx) {
                ans.push_back(xx);
                n -= xx;
            }
        }

        cout << ans.size() << endl;
        for(int x: ans) cout << x <<  ' ';
        cout << endl;
        return 0;
    }

    cout << "splittable\n";
    

    return 0;
}