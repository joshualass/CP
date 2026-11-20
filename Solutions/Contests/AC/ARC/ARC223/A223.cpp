#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

void solve() {
    
    ll n, w; cin >> n >> w;
    vector<array<ll,2>> a(n); //{w, v}
    for(auto &x : a) {
        for(auto &y : x) {
            cin >> y;
        }
    }    

    vector<ll> p(n), p2(n);
    for(int i = 0; i < n; i++) {
        p[i] = a[i][0];
        if(i) p[i] += p[i-1];
        p2[i] = a[i][1];
        if(i) p2[i] += p2[i-1];
    }

    ll res = 0;
    auto dfs = [&](auto self, int idx, ll we, ll cur) -> void {

        if(idx == -1) {
            res = max(res, cur);
            return;
        }

        if(we >= a[idx][0]) {
            if(we >= p[idx]) {
                cur += p2[idx];
                res = max(res, cur);
                return;
            } else {
                //case no take
                self(self, idx - 1, we, cur);
                //case take
                self(self, idx - 1, we - a[idx][0], cur + a[idx][1]);
            }
        } else {
            //cannot take
            self(self, idx - 1, we, cur);
        }
    };

    dfs(dfs, n - 1, w, 0);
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