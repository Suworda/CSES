#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

struct Tree{
    int n, LOG;
    vector<vector<int>> nxt, up;
    vector<int> val, dep;

    Tree(int _n): n(_n), LOG(__lg(n)+1), val(n+1), dep(n+1), nxt(n+1), up(LOG, vector<int>(n+1)){

    }

    void add_edge(int a, int b){
        nxt[a].push_back(b);
        nxt[b].push_back(a);
    }

    void build_up(int root = 1){
        auto dfs = [&](auto &&dfs, int u, int p) -> void{
            dep[u] = dep[p]+1;
            up[0][u] = p;
            
            for(int v: nxt[u]){
                if(v == p) continue;
                dfs(dfs, v, u);
            }
        };

        dfs(dfs, root, 0);

        for(int i=1; i<LOG; i++){
            for(int u=1; u<=n; u++){
                up[i][u] = up[i-1][up[i-1][u]];
            }
        }
    }

    int jump(int u, int k){
        for(int i=LOG-1; i>=0; i--){
            if((k >> i) & 1) u = up[i][u];
        }

        return u;
    }

    int lca(int a, int b){
        if(dep[a] < dep[b]) swap(a, b);

        a = jump(a, dep[a] - dep[b]);

        for(int i=LOG-1; i>=0; i--){
            if(up[i][a] != up[i][b]){
                a = up[i][a];
                b = up[i][b];
            }
        }

        if(a == b) return a;

        return up[0][a];
    }

    void add(int a, int b, int v){
        int anc = lca(a, b);

        val[a] += v;
        val[b] += v;

        val[anc] -= v; 
        val[up[0][anc]] -= v; 
    }

    vector<int> apply_diff(int root = 1){
        auto dfs = [&](auto &&dfs, int u, int p) -> int {
            for(int v: nxt[u]){
                if(v == p) continue;
                val[u] += dfs(dfs, v, u);
            }

            return val[u];
        };

        dfs(dfs, root, 0);

        vector<int> ans(n+1);
        for(int i=1; i<=n; i++){
            ans[i] = val[i];
        }

        return ans;
    }
};

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, m;
    cin >> n >> m;

    Tree tree(n);

    for(int i=0; i<n-1; i++){
        int a, b;
        cin >> a >> b;
        tree.add_edge(a, b);
    }

    tree.build_up();

    while(m--){
        int a, b;
        cin >> a >> b;
        tree.add(a, b, 1);
    }

    auto ans = tree.apply_diff();

    for(int i=1; i<=n; i++){
        cout << ans[i] << ' ';
    }
    cout << '\n';
    

}