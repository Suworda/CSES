#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

int LOG;

struct Tree{
    int n;
    vector<vector<int>> nxt, up;
    vector<int> in, out, dep;
    int timer = 1;

    Tree(int _n): n(_n), dep(n+1), in(n+1), out(n+1), nxt(n+1), up(LOG, vector<int>(n+1)) {}

    void add_edge(int a, int b){
        nxt[a].push_back(b);
        nxt[b].push_back(a);
    }

    void build(){
        auto dfs = [&](auto &&dfs, int u, int p) -> void {
            in[u] = timer++;
            dep[u] = dep[p] + 1;
            up[0][u] = p;

            for(int v: nxt[u]){
                if(v == p) continue;
                dfs(dfs, v, u);
            }

            out[u] = timer++;
        };

        dfs(dfs, 1, 1);

        for(int i=1; i<LOG; i++){
            for(int j=1; j<=n; j++){
                up[i][j] = up[i-1][up[i-1][j]];
            }
        }
    }

    int LCA(int x, int y){
        if(dep[x] > dep[y]) swap(x, y);
        
        auto valid = [&](int x, int y) -> bool {
            return in[x] <= in[y] && out[y] <= out[x];
        };
        
        for(int i=LOG-1; i>=0; i--){
            if(!valid(up[i][x], y)) x = up[i][x];
        }
        
        if(valid(x, y)) return x;
        return up[0][x];
    }

    int UP(int x, int k){
        for(int i=LOG-1; i>=0; i--){
            if((k >> i) & 1) x = up[i][x];
        }

        return x;
    }

};

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, q;
    cin >> n >> q;

    LOG = __lg(n) + 1;

    Tree tree(n);

    for(int i=1; i<=n-1; i++){
        int a, b;
        cin >> a >> b;
        tree.add_edge(a, b);
    }

    tree.build();

    // for(int i=1; i<=n; i++) cout << i << ' ' << tree.dep[i] << '\n';

    while(q--){
        int s, t, k;
        cin >> s >> t >> k;
        int lca = tree.LCA(s, t);

        int d1 = abs(tree.dep[lca] - tree.dep[s]);
        int d2 = abs(tree.dep[lca] - tree.dep[t]);

        // cout << "LCA : " << lca << '\n';

        if(k > d1 + d2) cout << -1 << '\n';
        else if(k <= d1) cout << tree.UP(s, k) << '\n';
        else cout << tree.UP(t, d2 - (k - d1)) << '\n';
    }
    
    // cout << "return 0";

}