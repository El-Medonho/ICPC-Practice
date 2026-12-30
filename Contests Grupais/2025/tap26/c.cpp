#include "bits/stdc++.h"

using namespace std;

typedef long long ll;
#define endl '\n'

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n), b(n);
    for(int& ai : a) cin >> ai;
    for(int& bi : b) cin >> bi;

    int turn = 0;
    int pass = 0;
    int x = -1, s = 0;

    while(pass < 2) {
        int played = 0;
        if(turn == 0) {
            for(int i = x+1; i < n; i++) {
                if(a[i] > s) {
                    s = a[i];
                    x = i;
                    played = true;
                    break;
                }
            }
        }else {
            for(int i = x+1; i < n; i++) {
                if(b[i] < s) {
                    s = b[i];
                    x = i;
                    played = true;
                    break;
                }
            }
        }

        if(!played) pass++;
        else pass = 0;

        turn = !turn;
    }

    cout << s << '\n';

    return 0;
}