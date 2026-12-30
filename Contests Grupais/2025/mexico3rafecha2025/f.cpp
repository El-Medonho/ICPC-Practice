#include <bits/stdc++.h>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define fastio ios::sync_with_stdio(0), cin.tie(nullptr)

using ll = long long;
using ull = unsigned long long;
using pii = pair<int,int>;
using pll = pair<ll,ll>;
using tiii = tuple<int,int,int>;
using tlll = tuple<ll,ll,ll>;

using ordered_set = tree<ll, null_type, less<ll>, rb_tree_tag, tree_order_statistics_node_update>;
using ordered_multiset = tree<ll, null_type, less_equal<ll>, rb_tree_tag, tree_order_statistics_node_update>;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

struct Step {
    int ok;
    int y;
    int x;
    int o;
    int i;
};

int dx[] = {-1,0,1,0}; //LURD
int dy[] = {0,-1,0,1};
string dir_to_char = "LURD";
vector<int> best[2][100][100][10001]; //ok,y,x,order,i

int main() {
    // fastio;
    
    // int n, m;
    // cin >> n >> m;
    
    // vector<string> grid(n);
    // for(string& line : grid) cin >> line;
    
    // auto inbounds = [&](int y, int x) {
    //     return 0 <= x && x < n
    //     && 0 <= y && y < m
    //     && grid[y][x] == '0';
    // };
    
    // int ax, ay;
    // cin >> ax >> ay;
    
    // int bx, by;
    // cin >> bx >> by;
    
    // int k;
    // cin >> k;
    
    // vector<string> orders(k+1);
    // for(int i = 1; i <= k; i++) {
    //     cin >> orders[i];
    //     orders[i] = "X" + orders[i];
    // }
    
    // queue<Step> q;
    
    // //order 0 is no order, index 0 for no order and orders strings are 1 indexed
    
    // for(int ok = 0; ok <= 1; ok++) {
    //     for(int y = 0; y < m; y++) {
    //         for(int x = 0; x < n; x++) {
    //             for(int o = 0 ; o <= k; o++) {
    //                 best[ok][y][x][o] = vector<int>(orders[o].size()+1, -1);
    //             }
    //         }
    //     }
    // }

    // for(int o = 0; o <= k; o++) {
    //     q.push({0,ay,ax,o,0});
    //     best[0][ay][ax][o][0] = 0;
    // }

    // while(!q.empty()) {
    //     auto [ok,y,x,o,i] = q.front();
    //     //cout << ok << ' ' << y << ' ' << x << ' ' << o << ' ' << i << ' ' << best[ok][y][x][o][i] << '\n';
    //     q.pop();
        
    //     for(int dir = 0; dir < 4; dir++) {
    //         int nx = x+dx[dir];
    //         int ny = y+dy[dir];
            
    //         if(!inbounds(ny,nx)) continue;
            
    //         if(o == 0) {
    //             for(int no = 0; no <= k; no++) {
    //                 if(best[ok][ny][nx][no][0] == -1) {
    //                     best[ok][ny][nx][no][0] = best[ok][y][x][o][0] + 1;
    //                     q.push({ok,ny,nx,no,0});
    //                 }
    //             }
    //         }else {
    //             if(dir_to_char[dir] != orders[o][i+1]) continue;
    //             if(i+1 < orders[o].size()-1) {
    //                 if(best[ok][ny][nx][o][i+1] == -1) {
    //                     best[ok][ny][nx][o][i+1] = best[ok][y][x][o][i] + 1;
    //                     q.push({ok,ny,nx,o,i+1});
    //                 }
    //             }else {
    //                 for(int no = 0; no <= k; no++) {
    //                     if(best[1][ny][nx][no][0] == -1) {
    //                         best[1][ny][nx][no][0] = best[ok][y][x][o][i] + 1;
    //                         q.push({1,ny,nx,no,0});
    //                     }
    //                 }
    //             }
    //         }
    //     }

    // }

    // cout << best[1][by][bx][0][0] << '\n';
}