#include "bits/stdc++.h"

using namespace std;

typedef long long ll;

int n;
vector<int> a, or_a;
int cnt = 0;
vector<pair<int,int>> ans;

void make_move(int i, int j) {
    cnt++;
    ans.emplace_back(i+1,j+1);
    assert(cnt <= 5000);
    vector<int> section(a.begin()+i, a.begin()+i+3);
    a.erase(a.begin()+i,a.begin()+i+3);
    a.insert(a.begin()+j,section.begin(),section.end());
}

vector<int> make_fake_move(vector<int> a, int i, int j) {
    // cout << "---BEGIN MOVE---" << endl;
    // for(int x : a) cout << x << ' ';
    // cout << endl;
    // cout << i << ' ' << j << endl;
    vector<int> section(a.begin()+i, a.begin()+i+3);
    a.erase(a.begin()+i,a.begin()+i+3);
    // for(int x : a) cout << x << ' ';
    // cout << endl;
    a.insert(a.begin()+j,section.begin(),section.end());
    // for(int x : a) cout << x << ' ';
    // cout << endl;
    // cout << "---END MOVE---" << endl;
    return a;
}

bool check() {
    vector<int> target = or_a;
    sort(target.begin(), target.end());
    
    cout << ans.size() << '\n';
    for(auto [i,j] : ans) {
        or_a = make_fake_move(or_a, i-1, j-1);
        cout << "Here" << endl;
    }
    
    return (or_a == target); 
}

void solve() {
    vector<int> p0(a.end()-5,a.end());
    
    vector<int> target = p0;
    sort(target.begin(), target.end());
    
    queue<vector<int>> q;
    q.push(p0);
    
    map<vector<int>,pair<vector<int>,pair<int,int>>> last;
    last[p0] = {p0,{-1,-1}};
    
    while(!q.empty()) {
        auto curr = q.front();
        // for(int x : curr) cout << x << ' ';
        // cout << endl;
        q.pop();
        for(int i = 0; i <= 2; i++) {
            for(int j = 0; j <= 2; j++) {
                vector<int> new_curr = make_fake_move(curr,i,j);
                if(!last.count(new_curr)) {
                    last[new_curr] = {curr,{i,j}};
                    q.push(new_curr);
                }
            }
        }
    }
    
    vector<int> curr = target;
    stack<pair<int,int>> stk;
    
    while(curr != p0) {
        auto [old,move] = last[curr];
        curr = old;
        stk.push(move);
    }

    while(!stk.empty()) {
        auto [i,j] = stk.top();
        stk.pop();
        make_move(n-5+i,n-5+j);
    }
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    cin >> n;

    a = vector<int>(n);
    for(int& ai : a) cin >> ai;
    or_a = a;
    
    for(int i = 0; i < n-5; i++) {
        int mn = INT_MAX, mnpos = -1;
        for(int j = i; j < n; j++) {
            if(a[j] < mn) {
                mn = a[j];
                mnpos = j;
            }
        }
        if(n-2 <= mnpos) {
            make_move(n-3,n-5);
            mnpos-=2;
        }
        make_move(mnpos,i);
    }


    solve();

    cout << cnt << '\n';

    for(auto [i,j] : ans) {
        cout << i << ' ' << j << '\n';
    }

    return 0;
} 