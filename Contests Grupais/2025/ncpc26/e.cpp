#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

vector<vector<string>> digits = {
    {
        {".##."},
        {"#..#"},
        {"#..#"},
        {"...."},
        {"#..#"},
        {"#..#"},
        {".##."},
    },

    {
        {"...."},
        {"...#"},
        {"...#"},
        {"...."},
        {"...#"},
        {"...#"},
        {"...."},
    },

    {
        {".##."},
        {"...#"},
        {"...#"},
        {".##."},
        {"#..."},
        {"#..."},
        {".##."},
    },

    {
        {".##."},
        {"...#"},
        {"...#"},
        {".##."},
        {"...#"},
        {"...#"},
        {".##."},
    },

    {
        {"...."},
        {"#..#"},
        {"#..#"},
        {".##."},
        {"...#"},
        {"...#"},
        {"...."},
    },

    {
        {".##."},
        {"#..."},
        {"#..."},
        {".##."},
        {"...#"},
        {"...#"},
        {".##."},
    },

    {
        {".##."},
        {"#..."},
        {"#..."},
        {".##."},
        {"#..#"},
        {"#..#"},
        {".##."},
    },

    {
        {".##."},
        {"...#"},
        {"...#"},
        {"...."},
        {"...#"},
        {"...#"},
        {"...."},
    },

    {
        {".##."},
        {"#..#"},
        {"#..#"},
        {".##."},
        {"#..#"},
        {"#..#"},
        {".##."},
    },

    {
        {".##."},
        {"#..#"},
        {"#..#"},
        {".##."},
        {"...#"},
        {"...#"},
        {".##."},
    },

    {
        {"...."},
        {"...."},
        {"...."},
        {"...."},
        {"...."},
        {"...."},
        {"...."},
    }

};

vector<string> flip(vector<string> a, vector<string> b) {
    for(int i = 0; i < 7; i++) {
        for(int j = 0; j < 4; j++) {
            if(b[i][j] == '#') a[i][j] = a[i][j] == '#' ? '.' : '#';
        }
    }
    return a;
}

vector<string> generate(int x) {
    vector<string> curr = digits[10];

    if(x == 0) return digits[0];

    while(x > 0) {
        int digit = x % 10;
        x /= 10;
        curr = flip(curr, digits[digit]);
    }

    return curr;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    vector<string> input(7);
    for(string& line : input) cin >> line;

    vector<int> ans;

    for(int i = 0; i <= 99; i++) {
        if(generate(i) == input) ans.push_back(i);
    }

    if(ans.empty()) {
        cout << "impossible\n";
    }else {
        for(int x : ans) cout << x << ' ';
        cout << '\n';
    }

    return 0;
}