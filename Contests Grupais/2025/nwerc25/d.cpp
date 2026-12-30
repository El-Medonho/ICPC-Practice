#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

double pi = 2*acos(0);

double calculate(int h, int n){
    h = min(h, n-h);
    double ang = pi * h / n;
    return 2*sin(ang/2);
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n; 
    cin >> n;
    // cout << pi << endl;

    // pair<double, int> ans = {0,0};
    // for(int i = 1; i < n; i++){
    //     int temp = __gcd(i, n);
    //     int N = n/temp;
    //     temp = i/temp;
    //     double cc = calculate(temp, N);
    //     if(cc > ans.first){
    //         ans = {cc, i};
    //     }
    // }

    pair<double, int> ans2 = {0, 0};
    int md = n/2;
    for(int i = 0; i < n; i++){
        int r = md+i;
        if(r < n && __gcd(r, n) == 1){
            ans2 = {calculate(r, n), r};
            break;
        }
        int l = md-i;
        if(l > 0 && __gcd(l, n) == 1){
            ans2 = {calculate(l, n), l};
            break;
        }
    }

    // assert(ans2.second == ans.second);

    cout << ans2.second << endl;

    return 0;
}