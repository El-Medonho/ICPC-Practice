#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n;
    cin >> n;

    vector<array<string,10>> lists(n, array<string,10>());

    for(auto& list : lists) {
        for(string& s : list) cin >> s;
    }

    map<string,array<int,11>> name_to_freq;

    for(auto& list : lists) {
        for(int i = 0; i < 10; i++) {
            name_to_freq[list[i]][i+1]++;
        }
    }

    for(auto& [name,freq] : name_to_freq) {
        freq[0] = accumulate(freq.begin(), freq.end(), 0);
    }

    vector<pair<array<int,11>,string>> freq_name;

    for(auto& [name,freq] : name_to_freq) {
        freq_name.emplace_back(freq,name);
    }

    sort(freq_name.rbegin(), freq_name.rend());

    if(freq_name.size() > 1 && freq_name[0].first == freq_name[1].first) {
        cout << "tie\n";
    }else {
        cout << freq_name[0].second << '\n';
    }

    return 0;
}