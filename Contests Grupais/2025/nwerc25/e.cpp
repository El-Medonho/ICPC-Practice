#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n;
    cin >> n;

    string lights;
    cin >> lights;

    map<char,int> color_to_int = {
        {'r',0},
        {'g',1},
        {'b',2}
    };

    vector<pair<int,char>> cnt_color = {
        {0,'r'},
        {0,'g'},
        {0,'b'}
    };

    for(char c : lights) {
        cnt_color[color_to_int[c]].first++;
    }

    sort(cnt_color.begin(), cnt_color.end());

    lights = "";
    for(auto [cnt,color] : cnt_color) {
        lights += string(cnt,color);
    }

    double ans = 0;

    if(ans == 0 && cnt_color[1].first == cnt_color[2].first && cnt_color[0].first > 0) {
        ans = 1.5;
        cnt_color.erase(cnt_color.begin());
        n--;
    }

    ans += 3*(n-cnt_color[2].first);

    cout << fixed << setprecision(15) << ans << '\n';

    return 0;
}