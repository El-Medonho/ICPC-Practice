#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

template<class T>
struct Point {
    typedef Point P;
    T x,y;
    explicit Point(T _x = 0, T _y = 0) : x(_x), y(_y) {}
    bool operator<(P p) const { return tie(x, y) < tie(p.x, p.y);}
    bool operator==(P p) const { return tie(x, y) == tie(p.x, p.y);}
    P operator-(P p) const { return P(x-p.x, y-p.y);}
    P operator*(T d) const { return P(x*d, y*d);}
    P operator/(T d) const { return P(x/d, y/d);}
    T cross(P p) const { return x*p.y - y*p.x;}
    T cross(P a, P b) const {return (a-*this).cross(b-*this);}
    T dist2() const { return x*x + y*y; }
    P perp() const { return P(-y, x);}
};
using P = Point<double>;
using PP = Point<int>;

P lineProj(P a, P b, P p, bool refl = true){
    P v = b - a;
    return p - v.perp()*(1+refl)*v.cross(p-a)/v.dist2();
}

const int diff = 100;

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n,k; cin >> n >> k;
    vector<P> st(0);
    st.reserve(n*n);
    n *= diff;

    ll A = n*n;

    for(int i = -n/2; i < n/2; i++){
        for(int j = -n/2; j < n/2; j++){
            st.emplace_back(i, j);
        }
    }

    while(k--){
        ll x1, x2, y1, y2; cin >> x1 >> y1 >> x2 >> y2;
        x1 *= diff; x2 *= diff; y1 *= diff; y2 *= diff;

        P a(x1, y1), b(x2, y2);

        vector<P> nst(0);
        nst.reserve(n*n);
        for(P p: st){
            if(p.cross(a, b) < 0) {
                nst.emplace_back(lineProj(a, b, p));
            } else {
                nst.push_back(p);
            }
        }

        st = nst;
    }
    
    set<PP> s;
    for(P p: st){
        // if(abs(p.x) > n/2 || abs(p.y) > n/2) continue;
        s.emplace(p.x+0.5, p.y+0.5);
    }
    
    double nA = s.size();

    cout << (int)(nA/A*100) << endl;

    return 0;
}