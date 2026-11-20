#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

void solve() {
    
    int n; cin >> n;
    vector<vector<int>> adj(n);
    for(int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        u--; v--;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> ss(n);

    auto dfs = [&](auto self, int i, int p) -> void {
        ss[i] = 1;
        for(int c : adj[i]) {
            if(c != p) {
                self(self, c, i);
                ss[i] += ss[c];
            }
        }  
    };

    dfs(dfs, 0, -1);

    vector<int> chops;

    auto dfschop = [&](auto self, int i, int p, int miss, int &chop) -> void {
        vector<array<int,2>> paths;
        for(int c : adj[i]) {
            if(c != p) {
                paths.push_back({ss[c], c});
            }
        }
        sort(paths.rbegin(), paths.rend());
        if(paths.empty()) {
            chop = min(chop, miss);
        } else {
            for(int c : adj[i]) {
                if(c != p) {
                    int worst = 0;
                    for(int j = 0; j < sz(paths); j++) {
                        if(paths[j][1] != c) {
                            worst = paths[j][0];
                            break;
                        }
                    }
                    self(self, c, i, max(worst, miss), chop);
                }
            }
        }
    };

    for(int c : adj[0]) {
        int chop = INT_MAX;
        dfschop(dfschop, c, 0, 0, chop);
        chops.push_back(chop);
    }

    int l = 0, r = n;
    while(l != r) {
        int m = (l + r) / 2;
        int ok = 1, cnt = 0;
        for(int i = 0; i < sz(adj[0]); i++) {
            int c = adj[0][i];
            if(ss[c] > m) {
                if(chops[i] > m) {
                    ok = 0;
                } else {
                    cnt++;
                }
            }
        }
        if(ok && cnt <= 2) {
            r = m;
        } else {
            l = m + 1;
        }
    }

    cout << n - l << '\n';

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