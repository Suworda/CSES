#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

int LOG;

signed main(){
    // ios::sync_with_stdio(false);
    // cin.tie(0);
    
    int n, q;
    cin >> n >> q;

    LOG = __lg(n) + 1;

    vector<vector<int>> up(LOG, vector<int>(n+1));

    up[0][1] = 0;
    for(int i=2; i<=n; i++){
        int e;
        cin >> e;
        up[0][i] = e;
    }

    for(int i=1; i<LOG; i++){
        for(int j=1; j<=n; j++){
            up[i][j] = up[i-1][up[i-1][j]];
        }
    }


    while(q--){
        int x, k;
        cin >> x >> k;
        for(int i=LOG-1; i>=0; i--){
            if((k >> i) & 1) x = up[i][x];
        }

        if(x) cout << x << '\n';
        else cout << -1 << '\n';
    }
}