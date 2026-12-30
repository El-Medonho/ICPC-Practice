#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n; cin >> n;

    int N = 3;
    vector<int> arr(3);
    for(int &i: arr) cin >> i;

    sort(arr.begin(), arr.end());

    if(arr[0] + n >= arr[1]) {cout << "impossible\n"; return 0;}

    cout << arr[0]+n << endl;


    return 0;
}