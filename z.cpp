#include "bits/stdc++.h"

using namespace std;

// #define endl '\n'
typedef long long ll;

const int mod = 1e9+7;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n; cin >> n;

	vector<int> occ(n+1, 0);

	for(int i = 0; i < n; i++){
		int x; cin >> x;
		occ[x]++;
	}

	vector<ll> pot(n+5, 1);

	for(int i = 1; i <= n; i++) pot[i] = pot[i-1]*2%mod;

	vector<int> ans(n+1, 0);

	for(int i = n; i > 0; i--){
		ll acc = 0;
		for(int j = i+i; j <= n; j+=i) acc += occ[j];

		ll b = pot[acc+occ[i]]-1;
		for(int j = i+i; j <= n; j+=i) {b -= ans[j]; b %= mod;}

		ans[i] = ((b%mod) + mod) % mod;
	}

	for(int i = 1; i <= n; i++) cout << ans[i] << ' ';
	cout << endl;

    return 0;
}