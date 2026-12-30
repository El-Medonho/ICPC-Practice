#include "bits/stdc++.h"

using namespace std;

#define endl '\n'
typedef long long ll;

bool isQ1(int x, int y){
    return (x<0 && y>0);
}

bool isQ2(int x, int y){
    return (x>0 && y>0);
}

bool isQ3(int x, int y){
    return (x<0 && y<0);
}

bool isQ4(int x, int y){
    return (x>0 && y<0);
}

void printa(int x, int maior){
    if(maior){
        if(x<-1){
            cout << x+1 << ".9 ";
        }
        if(x == -1){
            cout << "-" << 0 << ".9 ";
        }
        if(x>=0){
            cout << x << ".1 ";
        }
    }else{
        if(x<0){
            cout << x << ".1 ";
        }
        if(x>0){
            cout << x-1 << ".9 ";
        }
        if(x == 0){
            cout << "-" << 0 << ".1 ";
        }
    }
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> x(n), y(n);
    int q1=0, q2=0, q3=0, q4=0, p1=0, p2=0, p3=0, p4=0;
    for(int i=0; i<n; i++){
        cin >> x[i] >> y[i];

        if(isQ1(x[i], y[i])) q1++;
        if(isQ2(x[i], y[i])) q2++;
        if(isQ3(x[i], y[i])) q3++;
        if(isQ4(x[i], y[i])) q4++;

        if(x[i]==0 && y[i]>0) p1=1;
        if(x[i]==0 && y[i]<0) p3=1;
        if(x[i]>0 && y[i]==0) p2=1;
        if(x[i]<0 && y[i]==0) p4=1;
    }

    int done = 0;
    vector<array<int, 8> > resp;
    while(q1 || q2 || q3 || q4 || p1 || p2 || p3 || p4){
        if(p1){
            int maiorX = -2000, menorX = 2000, maiorY =-2000, menorY = 2000; 
            for(int i=0; i<n; i++){
                if(q1 && isQ1(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
                if(q2 && isQ2(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
                if(x[i]==0 && y[i]>0){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
            }
            resp.push_back({menorX, menorY, menorX, maiorY, maiorX, maiorY, maiorX, menorY});
            q1=0, q2=0;
            p1=0;
            continue;
        }
        if(p2){
            int maiorX = -2000, menorX = 2000, maiorY =-2000, menorY = 2000; 
            for(int i=0; i<n; i++){
                if(q2 && isQ2(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
                if(q4 && isQ4(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
                if(x[i]>0 && y[i]==0){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
            }
            resp.push_back({menorX, menorY, menorX, maiorY, maiorX, maiorY, maiorX, menorY});
            q2=0, q4=0;
            p2=0;
            continue;
        }
        if(p3){
            int maiorX = -2000, menorX = 2000, maiorY =-2000, menorY = 2000; 
            for(int i=0; i<n; i++){
                if(q3 && isQ3(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
                if(q4 && isQ4(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
                if(x[i]==0 && y[i]<0){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
            }
            resp.push_back({menorX, menorY, menorX, maiorY, maiorX, maiorY, maiorX, menorY});
            q3=0, q4=0;
            p3=0;
            continue;
        }
        if(p4){
            int maiorX = -2000, menorX = 2000, maiorY =-2000, menorY = 2000; 
            for(int i=0; i<n; i++){
                if(q1 && isQ1(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
                if(q3 && isQ3(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
                if(x[i]<0 && y[i]==0){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
                
            }
            resp.push_back({menorX, menorY, menorX, maiorY, maiorX, maiorY, maiorX, menorY});
            q1=0, q3=0;
            p4=0;
            continue;
        }

        if(q1 && q2){
            int maiorX = -2000, menorX = 2000, maiorY =-2000, menorY = 2000; 
            for(int i=0; i<n; i++){
                if(isQ1(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
                if(isQ2(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
            }
            resp.push_back({menorX, menorY, menorX, maiorY, maiorX, maiorY, maiorX, menorY});
            q1=0, q2=0;
            continue;
        }

        if(q2 && q4){
            int maiorX = -2000, menorX = 2000, maiorY =-2000, menorY = 2000; 
            for(int i=0; i<n; i++){
                if(isQ2(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
                if(isQ4(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
            }
            resp.push_back({menorX, menorY, menorX, maiorY, maiorX, maiorY, maiorX, menorY});
            q2=0, q4=0;
            continue;
        }

        if(q3 && q4){
            int maiorX = -2000, menorX = 2000, maiorY =-2000, menorY = 2000; 
            for(int i=0; i<n; i++){
                if(isQ3(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
                if(isQ4(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
            }
            resp.push_back({menorX, menorY, menorX, maiorY, maiorX, maiorY, maiorX, menorY});
            q3=0, q4=0;
            continue;
        }

        if(q1 && q3){
            int maiorX = -2000, menorX = 2000, maiorY =-2000, menorY = 2000; 
            for(int i=0; i<n; i++){
                if(isQ1(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
                if(isQ3(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
            }
            resp.push_back({menorX, menorY, menorX, maiorY, maiorX, maiorY, maiorX, menorY});
            q1=0, q3=0;
            continue;
        }

        if(q1){
            int maiorX = -2000, menorX = 2000, maiorY =-2000, menorY = 2000; 
            for(int i=0; i<n; i++){
                if(isQ1(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
            }
            resp.push_back({menorX, menorY, menorX, maiorY, maiorX, maiorY, maiorX, menorY});
            q1=0;
            continue;
        }

        if(q2){
            int maiorX = -2000, menorX = 2000, maiorY =-2000, menorY = 2000; 
            for(int i=0; i<n; i++){
                if(isQ2(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
            }
            resp.push_back({menorX, menorY, menorX, maiorY, maiorX, maiorY, maiorX, menorY});
            q2=0;
            continue;
        }

        if(q3){
            int maiorX = -2000, menorX = 2000, maiorY =-2000, menorY = 2000; 
            for(int i=0; i<n; i++){
                if(isQ3(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
            }
            resp.push_back({menorX, menorY, menorX, maiorY, maiorX, maiorY, maiorX, menorY});
            q3=0;
            continue;
        }

        if(q4){
            int maiorX = -2000, menorX = 2000, maiorY =-2000, menorY = 2000; 
            for(int i=0; i<n; i++){
                if(isQ4(x[i], y[i])){
                    maiorX = max(maiorX, x[i]);
                    menorX = min(menorX, x[i]);
                    maiorY = max(maiorY, y[i]);
                    menorY = min(menorY, y[i]);
                }
            }
            resp.push_back({menorX, menorY, menorX, maiorY, maiorX, maiorY, maiorX, menorY});
            q4=0;
            continue;
        }
    }

    cout << resp.size() << endl;
    for(array<int, 8> i : resp){
        printa(i[0], 0);
        printa(i[1], 0);
        printa(i[2], 0);
        printa(i[3], 1);
        printa(i[4], 1);
        printa(i[5], 1);
        printa(i[6], 1);
        printa(i[7], 0);
        cout << endl;
    }
    return 0;
}