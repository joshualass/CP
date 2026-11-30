#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

void solve() {
    
    int n, m; cin >> n >> m;
    vector<vector<array<int,2>>> adj(n);
    for(int i = 0; i < m; i++) {
        int u, v, c; cin >> u >> v >> c;
        u--; v--; c--;
        adj[u].push_back({v, c});
        adj[v].push_back({u, c});
    }

    vector<array<int,2>> vis(n);

    auto dfs = [&](auto self, int i, int c, int &f) -> void {
        if(vis[i][c]) {
            if(vis[i][c] == 1) f = 1;    
            return;
        }

        // cout << "i : " << i << " c : " << c << " f : " << f << " START" << endl;
        vis[i][c] = 1; 

        for(auto [to, toc] : adj[i]) {
            if(toc != c) {
                self(self, to, toc, f);
            }
        }

        vis[i][c] = 2;

        // cout << "i : " << i << " c : " << c << " f : " << f << " END" << endl;

        // for(auto [to, toc] : adj[i]) {
        //     self(self, to, 0, f);
        //     self(self, to, 1, f);
        // }
    };

    auto visit = [&](auto self, int i) -> void {
        if(vis[i][0] == 3) return;
        vis[i][0] = 3;
        vis[i][1] = 3;
        for(auto [to, toc] : adj[i]) {
            self(self, to);
        }
    };

    int res = 0;

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < 2; j++) {
            int f = 0;
            dfs(dfs, i, j, f);
            if(f) {
                res++;
                visit(visit, i);
            }
        }
    }

    cout << res << '\n';

}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int casi; cin >> casi;
    for(int i = 0; i < casi; i++) {

        solve();
    }

    return 0;
}