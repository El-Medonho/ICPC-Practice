#include "bits/stdc++.h"

using namespace std;

typedef long long ll;
#define endl '\n'

const int mxn = 1e5+5;

int n;
int a[mxn], b[mxn];

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);
    cin >> n;

    for(int i=1; i<=n; i++) cin >> a[i];
    for(int i=1; i<=n; i++) cin >> b[i];

    int menor = 0, maior = 0;
    for(int i=1; i<=n; i++) {maior = max(maior, a[i]); menor = min(menor, b[i]);}

    if(maior == 0 && menor == 0){
        cout << 0 << endl;
        return 0;
    }

    int resp = a[n];
    
    int maiorA = a[n], menorB = b[n];
    for(int i=n-1; i>=1; i--){

        if(a[i]<=menorB) resp = max(resp, a[i]);

        maiorA = max(maiorA, a[i]);
        menorB = min(menorB, b[i]);
    }

    vector<int> prefixA(n+1);
    for(int i=1; i<=n; i++) prefixA[i] = max(prefixA[i-1], a[i]);

    int respC = a[1];
    maiorA = a[n], menorB = b[n];
    for(int i=n; i>=1; i--){

        if(b[i] <= menorB && b[i]<=prefixA[i-1]) respC = max(respC, b[i]);

        maiorA = max(maiorA, a[i]);
        menorB = min(menorB, b[i]);
    }

    
    int respB = 1e9;
    maior = a[n];
    for(int i=n-1; i>=1; i--){
        maior = max(maior, a[i]);
        if(b[i] >= maior) respB=min(respB, b[i]);
    }

    cout << max(resp, respB) << endl;
    return 0;
}