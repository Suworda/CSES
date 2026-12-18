#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

const ll INF = 4e18;

struct DSU{
    int n, cnt;
    vector<int> fa, sz, t;

    DSU(int _n): n(_n), cnt(n), fa(n+1), sz(n+1, 1), t(n+1, INF){
        iota(fa.begin() ,fa.end(), 0);
        sz[0] = 0;
    }

    int find_p(int x){
        if(fa[x] == x) return x;
        return find_p(fa[x]);
    }

    int merge(int a, int b, int id){
        a = find_p(a);
        b = find_p(b);

        if(a == b) return false;

        if(sz[a] < sz[b]) swap(a, b);

        cnt--;
        sz[a] += sz[b];
        t[b] = id;

        fa[b] = a;
        return true;
    }

    bool same(int a, int b){
        return find_p(a) == find_p(b);
    }

    int query(int a, int b){
        if(!same(a, b)) return -1;
        
        int rst = 0;

        while(a != b){
            if(t[a] < t[b]){
                rst = t[a];
                a = fa[a];
            }
            else{
                rst = t[b];
                b = fa[b];
            }
        }

        return rst;

    }
};

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    
    int n, m, q;
    cin >> n >> m >> q;

    DSU dsu(n);

    for(int i=1; i<=m; i++){
        int a, b;
        cin >> a >> b;
        dsu.merge(a, b, i);
    }

    while(q--){
        int a, b;
        cin >> a >> b;
        cout << dsu.query(a, b) << '\n';
    }
}