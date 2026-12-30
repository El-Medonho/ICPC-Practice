#include "bits/stdc++.h"

using namespace std;

typedef long long ll;

string add(string a, string b) {
    int i = 0;
    int carry = 0;
    string ans = "0";
    for(; i < max(a.size(),b.size()); i++) {
        if(ans.size()-1 < i) ans.push_back('0');
        int da = (i < a.size() && a[i] == '1') ? 1 : 0;
        int db = (i < b.size() && b[i] == '1') ? 1 : 0;
        int nd = (da+db+carry) % 2;
        carry = da+db+carry > 1;
        ans[i] = '0'+nd;
    }

    if(carry) {
        ans.push_back('1');
    }

    return ans;
}

bool is_less(string& a, string& b) {
    for(int i = max(a.size(), b.size())-1; i >= 0; i--) {
        int da = (i < a.size() && a[i] == '1') ? 1 : 0;
        int db = (i < b.size() && b[i] == '1') ? 1 : 0;
        if(da < db) return true;
        if(da > db) return false;
    }

    return false;
}

string half(string s) {
    for(int i = 0; i < s.size()-1; i++) {
        assert(i+1 < s.size());
        s[i] = s[i+1];
    }
    s.back() = '0';
    return s;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    string s, d, m;
    cin >> s >> d >> m;

    reverse(s.begin(), s.end());
    reverse(d.begin(), d.end());
    reverse(m.begin(), m.end());
    
    string day = "0", cnt = "0", last = m, last_day = "0";
    
    while(true) {
        last_day = day;
        day = add(day, "1");
        cnt = add(cnt, "1");
        // cout << m << ' ' << day << ' ' << cnt << '\n';
        
        if(count(m.begin(), m.end(), '1') == 0) {
            break;
        }

        m = half(m);

        if(cnt == d) {
            m = add(m, s);
            // cout << m << '\n';
            if(!is_less(m, last)) {
                last_day = "Infinite money!";
                break;
            }
            cnt = "0";
            last = m;
        }
    }

    if(last_day != "Infinite money!") reverse(last_day.begin(), last_day.end());
    cout << last_day << '\n';

    // cout << 0b10001110101010101 << '\n';
    // cout << 0b100011101 << '\n';
    
    return 0;
}