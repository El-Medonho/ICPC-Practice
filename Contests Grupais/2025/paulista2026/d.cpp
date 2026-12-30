#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n; cin >> n;

    for(int i = 0; i < n; i++) cout << ' ';
    for(int i = 0; i <= n; i++) cout << '_';
    cout << endl;

    for(int i = 0; i < n-1; i++){
        for(int j = 1; j < n-i; j++) cout << ' ';
        cout << '/';
        for(int j = 0; j < n+1+2*i; j++) cout << ' ';
        cout << '\\';
        cout << endl;
    }

    cout << '/';
    for(int i = 0; i < n; i++) cout << '_';
    for(int i = 0; i < 2*n-1; i++) cout << ' ';
    cout << '\\';
    for(int i = 0; i <= n; i++) cout << '_';
    cout << endl;

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n+1; j++) cout << ' ';
        for(int j = 0; j < i; j++) cout << ' ';
        cout << '\\';
        for(int j = 0; j < n+1+2*(n-1-i); j++){
            if(i == n-1) cout << '_';
            else cout << ' ';
        }
        cout << '/';
        cout << endl;
    }


    return 0;
}