#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()
const ld inf = 1e18;

template<typename T>
ostream& operator<<(ostream& os, const vector<T> v) {
    for(auto x : v) os << x << " ";
    return os;
}

void solve() {
    
    int n, m; cin >> n >> m;
    vector<vector<int>> adj(n);
    for(int i = 0; i < m; i++) {
        int u, v; cin >> u >> v;
        u--; v--;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<ld> e(n, inf), w(n, inf);

    for(int i = 0; i < n; i++) {
        ld lo = inf;
        int who = -1;
        for(int j = 0; j < n; j++) {
            if(w[j] == inf) {
                ld s = 0;
                int ic = 0;
                for(int to : adj[j]) {
                    if(e[to] == inf) {
                        ic++;
                        s++;
                    } else {
                        s += e[to];
                    }
                }
                ld z = sz(adj[j]);

                ld f = 1 - ((ld) 1) / ((ld) z) * ((ld) ic);
                ld score = ((ld) 1) / z * s / f;

                if(j == n - 1) score = 0;

                if(score < lo) {
                    lo = score;
                    who = j;
                }
            }
        }

        // cout << "who : " << who << endl;

        w[who] = lo;
        for(int to : adj[who]) {
            if(e[to] == inf) {
                e[to] = 1 + w[who];
            }
        }
        if(e[who] == inf) {
            e[who] = 1 + w[who];
            if(who == n - 1) e[who] = 0;
        }
    }

    // cout << "e : " << e << endl;
    // cout << "w : " << w << endl;

    cout << fixed << setprecision(15) << e[0] << '\n';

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