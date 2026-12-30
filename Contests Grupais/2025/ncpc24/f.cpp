#include "bits/stdc++.h"

using namespace std;

typedef long long ll;
using pii = pair<int,int>;

template<class T>
struct Point {
    typedef Point P;
    T x, y;
    Point(T x_=0, T y_=0) : x(x_), y(y_) {}
    P operator-(P p) const {return P(x-p.x, y-p.y);}
    T cross(P p) const { return x*p.y - y*p.x; }
    double cross(P a, P b) const { return (a-*this).cross(b-*this);}
    T dot(P p) const { return x*p.x + y*p.y; }
};
using P = Point<int>;

double polygonArea2(vector<Point<double>> &v) {
    double a = v.back().cross(v[0]);
    for(int i = 0; i < v.size()-1; i++) {
        a += v[i].cross(v[i+1]);
    }
    return a;
}

bool isReflex(P s, P t) {
    auto c = s.cross(t);
    return c ? (c < 0) : (s.dot(t) < 0);
}

bool angleCmp(P base, P s, P t) {
    // int r = isReflex(base, s) - isReflex(base, t);
    // return r ? (r < 0) : (0 < s.cross(t));
    // return base.cross(s, t)/s.dot(t);
    return atan2(s.y-base.y, s.x-base.x) > atan2(t.y-base.y, t.x-base.x);
}

vector<set<int>> g;
map<pii,int> coord_to_node;
vector<pii> node_to_coord;

int64_t dfs(int u, int last, set<pii>& vis, vector<Point<double>>& poly) { //nxt, area
    // cout << "in: " << u << endl;
    // vis[u] = true;

    P base;
    base = P(node_to_coord[u].first, node_to_coord[u].second);
    // if(last == -1) base = P(node_to_coord[u].first, node_to_coord[u].second-1);
    // else base = P(node_to_coord[last].first, node_to_coord[last].second);
    // linha para comparar, muda no caso do primeiro
    vector<P> poss;
    for(int v : g[u]) {
        poss.push_back(P(node_to_coord[v].first, node_to_coord[v].second));
    }
    if(last == -1) poss.push_back(P(node_to_coord[u].first, node_to_coord[u].second-1));
    
    sort(poss.begin(), poss.end(), [base](P a, P b) {
        return angleCmp(base, a, b);
    });

    // if(u >= 0) {
        // cout << base.x << ' ' << base.y << '\n';
        // for(auto [x,y] : poss) {
        //     cout << "Order: " << x << ' ' << y << '\n';
        // }
    // }
    
    int nxt = -1;
    // if(last == -1) {
    //     nxt = coord_to_node[{poss.back().x, poss.back().y}];
    // }else {
    //     if(last != coord_to_node[{poss.back().x, poss.back().y}]) {
    //         nxt = coord_to_node[{poss.back().x, poss.back().y}];
    //     }else {
    //         nxt = coord_to_node[{poss[poss.size()-2].x, poss[poss.size()-2].y}];
    //     }
    // }

    if(last != -1) {
        pii Last = pii(poss.back().x, poss.back().y);
        for(auto[x, y]: poss){
            if(pii(x,y) == node_to_coord[last]) {
                nxt = coord_to_node[Last];
            }
            Last = pii(x, y);
        }
    } else {
        reverse(poss.begin(), poss.end());
        pii Last = pii(poss.back().x, poss.back().y);
        for(auto[x, y]: poss){
            if(pii(x,y) == pii(node_to_coord[u].first, node_to_coord[u].second-1)) {
                nxt = coord_to_node[Last];
            }
            Last = pii(x, y);
        }
    }

    if(vis.find(make_pair(min(u, nxt), max(u, nxt))) == vis.end()) {
        vis.insert(make_pair(min(u, nxt), max(u, nxt)));
        dfs(nxt, u, vis, poly);
        poly.emplace_back(node_to_coord[u].first, node_to_coord[u].second);
    }
    

    return nxt;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);
    
    int f;
    cin >> f;


    //SOMAR UM EM TODOS

    for(int i = 0; i < f; i++) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        x1 += 1; x2 += 1; y1 += 1; y2 += 1;
        if(coord_to_node.count({x1,y1}) == 0) {
            int node = node_to_coord.size();
            node_to_coord.push_back({x1,y1});
            coord_to_node[{x1,y1}] = node;
        }
        if(coord_to_node.count({x2,y2}) == 0) {
            int node = node_to_coord.size();
            node_to_coord.push_back({x2,y2});
            coord_to_node[{x2,y2}] = node;
        }

        g.resize(node_to_coord.size());

        g[coord_to_node[{x1,y1}]].insert(coord_to_node[{x2,y2}]);
        g[coord_to_node[{x2,y2}]].insert(coord_to_node[{x1,y1}]);
    }

    int n = coord_to_node.size();
    double ans = 0;

    map<int, pii> points_sorted;

    for(int i = 0; i < n; i++) points_sorted[i] = node_to_coord[i];

    while(true) {
        pii left = {1e9+5, 1e9+5};
        for(auto[ind, pp]: points_sorted) left = min(left, pp);
        if(left == pii(1e9+5,1e9+5)) break;
        
        int l1 = coord_to_node[left];
        set<pii> vis;
        vector<Point<double>> poly;
        int l2 = dfs(l1, -1, vis, poly);
        // for(auto [x,y] : poly) {
        //     cout << "Poly: " << x << ' ' << y << endl;
        // }
        // cout << "Poly Area: " << polygonArea2(poly) << endl;
        double curr = polygonArea2(poly)/2;
        ans += curr*curr;

        g[l1].erase(l2);
        g[l2].erase(l1);

        
        queue<int> q;
        
        for(int u = 0; u < n; u++) {
            if(g[u].size() == 1) q.push(u);
        }
        
        while(!q.empty()) {
            int u = q.front();
            // cout << "Here " << u << endl;
            q.pop();

            points_sorted.erase(u);
            node_to_coord[u] = {-1,-1};

            for(int v : g[u]) {
                g[v].erase(find(g[v].begin(), g[v].end(), u));
                if(g[v].size() == 1) q.push(v);
            }
            g[u].clear();
        }
    }

    cout << ans << '\n';

    return 0;
}