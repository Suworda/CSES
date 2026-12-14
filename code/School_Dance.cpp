#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

struct Graph{
    int n, m;
    vector<vector<int>> L;
    vector<int> match;
    vector<int> vis;
    int timer = 0;

    Graph(int _n, int _m): n(_n), m(_m), L(n+1), vis(m+1), match(m+1){}

    void add_edge(int a, int b){
        L[a].push_back(b);
    }

    bool dfs(int u){
        for(int v: L[u]){
            if(vis[v] == timer) continue;
            vis[v] = timer;
            if(match[v] == 0 || dfs(match[v])){
                match[v] = u;
                return true;
            }
        }
        return false;
    }
};

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, m, k;

    cin >> n >> m >> k;
    Graph g(n, m);

    while(k--){
        int a, b;
        cin >> a >> b;
        g.add_edge(a, b);
    }

    int ans_cnt = 0;
    for(int u=1; u<=n; u++){
        g.timer++;
        ans_cnt += g.dfs(u);
    }
    
    cout << ans_cnt << '\n';

    for(int v=1; v<=m; v++){
        if(g.match[v]) cout << g.match[v] << ' ' << v << '\n';
    }
    
}