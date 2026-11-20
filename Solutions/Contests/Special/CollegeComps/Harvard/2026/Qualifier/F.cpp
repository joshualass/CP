#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (ll) (x).size()

template<typename T>
ostream& operator<<(ostream& os, const vector<T> v) {
    for(auto x : v) os << x << " ";
    return os;
}

void solve() {
    
    ll n, k; cin >> n >> k;
    // cout << "k : " << k << endl;

    vector<vector<ll>> visadd(k + 1);
    vector<ll> vis(k + 1);

    auto add = [&](ll x) -> void {
        if(vis[x]) return;
        vis[x] = 1;
        for(ll i = 2; i * x <= k; i++) {
            // cout << "i : " << i << " i*x : " << i * x << endl;
            visadd[i].push_back(i * x);
        }
    };

    add(1);
    for(ll i = 0; i < n; i++) {
        ll x; cin >> x;
        if(x > k) continue;
        // cout << "x : " << x << endl;
        // cout << "x : " << x << " va[x] : " << visadd[x] << endl;
        vector<ll> c = visadd[x];
        visadd[x].clear();
        for(ll y : c) {
            // cout << "y : " << y << endl;
            add(y);
        }
    }

    for(ll i = k; i >= 1; i--) {
        if(vis[i]) {
            cout << i << '\n';
            return;
        }
    }

}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    ll casi; cin >> casi;
    for(ll i = 0; i < casi; i++) {

        solve();
    }

    return 0;
}