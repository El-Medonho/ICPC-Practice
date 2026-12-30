#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;
typedef unsigned long long ull;

static int C;
template<int M, class B> struct A{
    int x;
    B b;
    A(int x=0) : x(x), b(x) {}
    A(int x, B b) : x(x), b(b) {}
    A operator+(A o) {int y = x+o.x; return { y - (y>=M)*M, b+o.b};}
    A operator-(A o) {int y = x-o.x; return { y + (y<0)*M, b-o.b};}
    A operator*(A o) {return { (int)(1LL*x*o.x%M), b*o.b};}
    explicit operator ull() {return x ^ (ull)b << 21;}
    bool operator==(A o) const {return (ull)*this == (ull)o;}
    bool operator<(A o) const {return (ull)*this < (ull)o;}
};

typedef A<1000000007, A<1000000009, unsigned> > H;

struct Hashing{
    int n;
    vector<H> ha, pw;
    Hashing(vector<int> &str) : n((int)str.size()), ha(n+1), pw(n+1) {
        pw[0]=1;
        for(int i=0; i<n; i++){
            ha[i+1] = ha[i] * C + str[i],
            pw[i+1] = pw[i] * C;
        }
    }
    H range(int a, int b){
        return ha[b] - ha[a] * pw[b-a];
    }
};

H hashString(vector<int>&v) {H h{}; for(int i:v) h = h*C+i; return h;}

#include <sys/time.h>

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    timeval tp;
    gettimeofday(&tp, 0);
    C = (int)tp.tv_usec;
    assert((ull)(H(1)*2+1-3) == 0);

    int n, k;
    cin >> n >> k;

    vector<int> v(k);
    for(int i=0; i<k; i++) v[i]=i;

    Hashing sla(v);

    H agr = hashString(v);

    vector<ull> hashes(n+1);
    hashes[0] = (ull) agr;

    map<ull, int> cont;
    cont[(ull)agr] = 1;

    for(int i=0; i<n; i++){
        int l, r;
        cin >> l >> r;
        l--, r--;

        agr = agr - sla.pw[k - l - 1] * v[l];
        agr = agr - sla.pw[k - r - 1] * v[r];

        swap(v[l], v[r]);

        agr = agr + sla.pw[k - l - 1] * v[l];
        agr = agr + sla.pw[k - r - 1] * v[r];

        hashes[i+1] = (ull) agr;
        cont[(ull)agr]++;
    }
    ll resp = 0;
    for(auto[k, v]:cont){
        if(v == 1) continue;
        ll soma = (ll)(1 + v-1) * (ll)(v-1) / 2;
        resp += soma;
    }
    cout << resp << endl;
    return 0;
}