#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n; cin >> n;
    string s; cin >> s;
    int sum0 = 0, sum1 = 0, sum2 = 0;
    for(char c: s){
        if(c == 'r') sum0++;
        if(c == 'g') sum1++;
        if(c == 'b') sum2++;
    }

    vector<int> arr = {sum0, sum1, sum2};

    sort(arr.rbegin(), arr.rend());

    double bans = 0, ans = 0;
    if(arr[2] == 0){
        cout << fixed << setprecision(10) << ((double)arr[1]*3) << endl;
        return 0;
    }

    vector<vector<double>> dp(101, vector<double>(101, 0));
    dp[arr[0]][arr[1]] = 1;
    int b = arr[0] + arr[1];
    for(int g = 0; g < arr[2]; g++){
        for(int i = 0; i < b+g; i++){
            int j = b+g-i;
            dp[i+1][j] += dp[i][j]/2;
            dp[i][j+1] += dp[i][j]/2;
        } ans += 1.5;
    }

    for(int i = 0; i < b+arr[2]; i++){
        int j = b+arr[2]-i;

        int mn = min(i, j);
        ans += dp[i][j] * mn * 3;
    }
    ans += bans;

    cout << fixed << setprecision(10) << ans << endl;

    return 0;
}