#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

const int inf = 1e5;

void print(pair<int,int> a){
    cout << a.first << ' ' << a.second << endl;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    pair<int,int> ps, pt, pp;

    cin >> ps.first >> ps.second;
    cin >> pt.first >> pt.second;
    cin >> pp.first >> pp.second;

    pair<int,int> mps = {ps.first - pp.first, ps.second - pp.second}, mpt = {pt.first - pp.first, pt.second - pp.second};

    vector<pair<int,int>> ans(0);

    // ans.push_back(ps);

    pair<int,int> nps = ps, npt = pt;

    if(mps.first <= 0 && mps.second <= 0) nps = {-inf, -inf};
    else if(mps.first >= 0 && mps.second <= 0) nps = {inf, -inf};
    else if(mps.first <= 0 && mps.second >= 0) nps = {-inf, inf};
    else if(mps.first >= 0 && mps.second >= 0) nps = {inf, inf};

    if(mpt.first <= 0 && mpt.second <= 0) npt = {-inf, -inf};
    else if(mpt.first >= 0 && mpt.second <= 0) npt = {inf, -inf};
    else if(mpt.first <= 0 && mpt.second >= 0) npt = {-inf, inf};
    else if(mpt.first >= 0 && mpt.second >= 0) npt = {inf, inf};

    // print(mps); print(mpt);

    if(nps == npt){
        ans.push_back(nps);
    }
    else if(nps.first == npt.first || nps.second == npt.second) {
        ans.push_back(nps);
        ans.push_back(npt);
    } else {
        ans.push_back(nps);
        ans.emplace_back(nps.first * (-1), nps.second);
        ans.push_back(npt);
    }

    // ans.push_back(pt);

    cout << ans.size() << endl;

    for(auto[a, b]: ans) cout << a << ' ' << b << endl;


    return 0;
}