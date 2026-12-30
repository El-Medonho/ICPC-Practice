#include "bits/stdc++.h"

using namespace std;

typedef long long ll;

int ans = 1e9;
vector<int> w(16), w1, w2;
int n;

int solve() {
    int n1 = w1.size();
    int n2 = w2.size();
    vector<vector<int>> dp(n1+1, vector<int>(n2+1, 1e9));
    dp[0][0] = 0;

    vector<int> sum1(n1+1), sum2(n2+1);
    for(int i = 1; i <= n1; i++) sum1[i] = sum1[i-1] + w1[i-1];
    for(int i = 1; i <= n2; i++) sum2[i] = sum2[i-1] + w2[i-1];


    for(int i1 = 0; i1 <= n1; i1++) {
        for(int i2 = 0; i2 <= n2; i2++) {
            if(i1 == 0 && i2 == 0) continue;
            int case1 = (i1-1 >= 0) ? dp[i1-1][i2] : 1e9;
            int case2 = (i2-1 >= 0) ? dp[i1][i2-1] : 1e9; 
            dp[i1][i2] = max(
                abs(sum1[i1]-sum2[i2]),
                min(case1, case2)
            );
        }
    }

    return dp[n1][n2];
}

void generate(int i = 0) {
    if(i == n) {
        ans = min(ans, solve());
        return;
    }

    w1.push_back(w[i]);
    generate(i+1);
    w1.pop_back();

    w2.push_back(w[i]);
    generate(i+1);
    w2.pop_back();
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    cin >> n;

    for(int i = 0; i < n; i++) cin >> w[i];

    generate();

    cout << ans << '\n';

    return 0;
}