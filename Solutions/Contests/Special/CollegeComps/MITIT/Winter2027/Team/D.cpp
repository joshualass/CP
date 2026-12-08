#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

template<typename T>
ostream& operator<<(ostream& os, const vector<T> v) {
    for(auto x : v) os << x << " ";
    return os;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n; cin >> n;
    vector<vector<int>> adj(n);
    for(int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        u--; v--;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> path(n);
    auto dfs = [&](auto self, int i, int p) -> void {
        // cout << "i : " << i << " p : " << p << endl;
        if(i == 1) {
            path[i] = 1;
            return;
        }
        int f = 0;
        for(int c : adj[i]) {
            if(c != p) {
                self(self, c, i);
                f |= path[c];
            }
        }
        path[i] = f;
    };

    dfs(dfs, 0, -1);

    vector<int> m(n, n);
    auto subtreemin = [&](auto self, int i, int p) -> void {
        m[i] = i;
        for(int c : adj[i]) {
            if(c != p) {
                self(self, c, i);
                m[i] = min(m[i], m[c]);
            }
        }
    };

    vector<int> pc(n, n);
    auto computer = [&](auto self, int i, int p, int notroute) -> void {
        priority_queue<array<int,2>> pq;
        pq.push({notroute, -1});
        int best = notroute;
        for(int c : adj[i]) {
            if(c != p) {
                best = min(best, m[c]);
                pq.push({m[c], c});
                if(sz(pq) > 2) pq.pop();
            }
        }
        pc[i] = best;
        vector<array<int,2>> a;
        while(!pq.empty()) {
            auto [score, c] = pq.top();
            pq.pop();
            a.push_back({score, c});
        }
        sort(a.rbegin(), a.rend());
        for(int c : adj[i]) {
            if(c != p) {
                int give = notroute;
                for(auto [score, ch] : a) {
                    if(c != ch) {
                        give = min(give, score);
                    }
                }
                self(self, c, i, give);
            }
        }
    };

    vector<int> vis2(n, -1);
    auto mark = [&](auto self, int i, int p, int color) -> void {
        vis2[i] = color;
        for(int c : adj[i]) {
            if(c != p) {
                self(self, c, i, color);
            }
        }
    };

    vector<int> ch(n, -1);
    auto findch = [&](auto self, int i, int p, int gg) -> void {
        ch[i] = gg;
        for(int c : adj[i]) {
            if(c != p) {
                self(self, c, i, gg);
            }
        }
    };

    for(int i = 0; i < 2; i++) {
        int color = i;
        int p = -1;
        for(int to : adj[i]) {
            if(path[to]) {
                p = to;
                break;
            }
        }
        assert(p != -1);
        subtreemin(subtreemin, i, p);
        computer(computer, i, p, n);
        mark(mark, i, p, color);
        for(int to : adj[i]) {
            if(path[to] == 0) {
                findch(findch, to, i, to);
            }
        }
    }

    // cout << "path : " << path << endl;
    // cout << "min : " << m << endl;
    // cout << "pc : " << pc << endl;
    // cout << "mark : " << vis2 << endl;
    // cout << "ch : " << ch << endl;

    int min_out = n;
    for(int i = 0; i < n; i++) {
        if(vis2[i] == -1 && path[i] == 0) min_out = min(min_out, i);
    }

    int q; cin >> q;
    for(int qq = 0; qq < q; qq++) {

        int x, y; cin >> x >> y;
        x--; y--;
        int res = n;
        if(vis2[x] != -1 && vis2[y] != -1 && vis2[x] != vis2[y]) {
            res = min({min_out, pc[x], pc[y]});
        } else {
            if(vis2[y] == -1) swap(x, y);
            if(vis2[y] == -1) {
                res = 0;
            } else {
                if(vis2[x] == -1) {
                    res = 1 - vis2[y];
                } else {
                    res = 1 - vis2[x];
                    // cout << "default : " << res << endl;
                    if(ch[x] == ch[y]) res = min(res, vis2[x]);
                    // cout << "case 67" << endl;
                }
            }
        }
        cout << res + 1 << '\n';
    }

    return 0;
}
