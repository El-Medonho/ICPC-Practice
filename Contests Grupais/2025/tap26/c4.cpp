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
    
    vector<int> is_a_resp(n), is_b_resp(n);
    vector<int> max_suf_a(n, INT_MIN), min_resp_suf_b(n, INT_MAX), min_suf_b(n, INT_MAX);
    
    min_suf_b[n-1] = min_resp_suf_b[n-1] = b[n-1];
    max_suf_a[n-1] = a[n-1];
    is_a_resp[n-1] = is_b_resp[n-1] = true;
    for(int i = n-2; i >= 0; i--) {
        min_suf_b[i] = min(b[i], min_suf_b[i+1]);
        max_suf_a[i] = max(a[i], max_suf_a[i+1]);
        
        is_a_resp[i] = a[i] <= min_suf_b[i+1];
        is_b_resp[i] = b[i] >= max_suf_a[i+1];
        
        min_resp_suf_b[i] = min_resp_suf_b[i+1];
        if(is_b_resp[i]) min_resp_suf_b[i] = min(b[i], min_resp_suf_b[i]);
    }
    
    int best_a = INT_MIN;
    for(int i = 0; i < n; i++) {
        if(is_a_resp[i]) best_a = max(best_a, a[i]);
    }

    int best_ab = min(0, min_resp_suf_b[0]);
    for(int i = 0; i < n-1; i++) {
        if(min_resp_suf_b[i+1] > a[i]) continue;
        int curr = min(a[i], min_resp_suf_b[i+1]);
        best_ab = max(best_ab, curr);
    }

    // cout << best_a << ' ' << best_ab << '\n';
    cout << max(best_a, best_ab) << '\n';

    return 0;
}