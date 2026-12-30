#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;



signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);
    int n;
    cin >> n;

    int l = 1, r = 1000, found = 0, wrong = 0;

    for(int i=0; i<n; i++){
        int a, b;
        char c;
        cin >> a >> b >> c;

        int s = a + b;
        int m = s / 2;

        if(c == 'A'){
            int lastr = r;
            if(s & 1) r = min(r, m);
            else r = min(r, m-1);
            if(found && lastr != r){
                wrong = 1;
            }
        }else if(c == 'B'){
            int lastl = l;
            l = max(l, m+1);
            if(found && l != lastl){
                wrong = 1;
            }
        }else{
            if(s & 1){
                wrong = 1;
            }
            int lastl = l, lastr = r;

            r = m, l = m;
            
            if(found && (lastl != l || lastr != r)){
                wrong = 1;
            }

            found = 1;
        }
        if(l>r){
            wrong = 1;
        }
    }
    if(wrong){
        cout << '*' << endl;
    }else{
        cout << l << ' ' << r << endl;
    }

    return 0;
}