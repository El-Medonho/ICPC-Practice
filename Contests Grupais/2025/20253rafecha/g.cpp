#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
#define double long double
typedef long long ll;

template<class T>
struct Point{
    typedef Point P;
    T x, y;
    explicit Point(T x_=0, T y_=0) : x(x_), y(y_) {}
    bool operator<(P p) const { return tie(x, y) < tie(p.x, p.y);}
    bool operator==(P p) const { return tie(x, y) == tie(p.x, p.y);}
    P operator+(P p) const { return P(x+p.x, y+p.y);}
    P operator-(P p) const { return P(x-p.x, y-p.y);}
    P operator*(T d) const {return P(x*d, y*d);}
    P operator/(T d) const {return P(x/d, y/d);}
    T cross(P p) const {return x*p.y - y*p.x;}
    T cross(P a, P b) const {return (a-*this).cross(b-*this);}
    T dist2() const {return x*x + y*y;}
    T dot(P p) const {return x*p.x + y*p.y;}
    double dist() const {return sqrt((double) dist2());}
};

// Returns -1 if a < b, 0 if a = b and 1 if a > b.
int cmp_double(double a, double b = 0, double eps = 1e-12) {
    return a + eps > b ? b + eps > a ? 0 : 1 : -1;
}

using P = Point<double>;

template<class T> int sgn(T x) {return (x>0) - (x<0);}

vector<P> convexHull(vector<P> &pts){
    if(pts.size() <= 1) return pts;
    sort(pts.begin(), pts.end());
    vector<P> h(pts.size()+1);
    int s = 0, t = 0;
    for(int it=2; it--; s = --t, reverse(pts.begin(), pts.end()))
        for(P p:pts){
            while(t>=s+2 && h[t-2].cross(h[t-1], p)<=0) t--;
            h[t++]=p;
        }

    return {h.begin(), h.begin()+t - (t == 2 && h[0]==h[1])};
}

template<class P>
int sideOf(const P s, P e, P p){return sgn(s.cross(e, p));}

double segDist(P &s, P &e, P &p){
    if(s == e) return (p-s).dist();
    auto d = (e - s).dist2(), t = min(d, max((double).0, (p-s).dot(e-s)));
    return ((p-s)*d-(e-s)*t).dist()/d;
}

template<class P> bool onSegment(P s, P e, P p){
    return segDist(s, e, p) <= 1e-12;
}

bool inHull(const vector<P> &l, P p, bool strict = true){
    int a = 1, b = l.size()-1, r = !strict;
    if(l.size()<3) return r && onSegment(l[0], l.back(), p);
    if(sideOf(l[0], l[a], l[b])>0) swap(a, b);
    if(sideOf(l[0], l[a], p)>=r || sideOf(l[0], l[b], p)<= -r) return false;
    while(abs(a-b)>1){
        int c = (a + b)/2;
        (sideOf(l[0], l[c], p)>0?b:a) = c;
    }
    return sgn(l[a].cross(l[b], p)<r);
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n;
    double h;
    cin >> n >> h;

    vector<pair<P, double> > islands(n);

    for(int i=0; i<n; i++){
        cin >> islands[i].first.x >> islands[i].first.y >> islands[i].second;
    }

    P ponto;
    cin >> ponto.x >> ponto.y;

    double l=0, r = 2e9, resp = -1;
    int can = 0;
    int cont = 170;

    vector<P> pode;
    pode.reserve(n);
    while(cmp_double(l, r)==-1){
        double mid = (l+r)/2;

        for(int i=0; i<n; i++){
            if(cmp_double(islands[i].second, (h - mid)) != -1) pode.push_back(islands[i].first);
        }

        vector<P> hull = convexHull(pode);

        bool ans = inHull(hull, ponto);
    
        if(ans && hull.size()==4){
            if(onSegment(hull[0], hull[2], ponto) && onSegment(hull[1], hull[3], ponto)) ans = 0;
        }

        if(ans){
            r = mid;
            can = 1;
            resp = mid;
        }else{
            l = mid;
        }
        pode.clear();
        
    }
    if(can){
        cout << fixed << setprecision(8) << resp << endl;
    }else{
        cout << -1 << endl;
    }
    return 0;
}