#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()
const ll inf = 1e18;

template<typename T>
ostream& operator<<(ostream& os, const vector<T> v) {
    for(auto x : v) os << x << " ";
    return os;
}

void solve() {
    
    ll n, k; cin >> n >> k;
    vector<ll> a(n);
    for(ll &x : a) cin >> x;

    ll l = 0, r = 1e9;
    while(l != r) {
        ll ops = 0;
        ll m = (l + r) / 2;
        vector<ll> b(n, -1);
        ll mx = 0;
        for(int i = 0; i < n * 2; i++) {
            int idx = i % n;
            mx = max(mx - m, a[idx]);
            b[idx] = max(b[idx], mx);
        }
        mx = 0;
        for(int i = 0; i < n * 2; i++) {
            int idx = (n * 2 - i) % n;
            mx = max(mx - m, a[idx]);
            b[idx] = max(b[idx], mx);
        }
        for(int i = 0; i < n; i++) {
            ops += b[i] - a[i];
        }

        // priority_queue<array<ll,2>> pq;
        // vector<int> vis(n);

        // auto pushq = [&](ll x, ll val) -> void {
        //     if(vis[x] == 0 && val > b[x]) {
        //         pq.push({val, x});
        //         b[x] = val;
        //     }
        // };

        // for(int i = 0; i < n; i++) {
        //     pushq(i, a[i]);
        // }


        // while(!pq.empty()) {
        //     auto [val, x] = pq.top();
        //     pq.pop();
        //     if(vis[x]) continue;
        //     // cout << "val : " << val << " x : " << x << endl;
        //     vis[x] = 1;
        //     ops += b[x] - a[x];
        //     int nx = (x + 1) % n, pv = (x + n - 1) % n;
        //     pushq(nx, b[x] - m);
        //     pushq(pv, b[x] - m);
        // }

        // cout << "m : " << m << " b : " << b << " ops : " << ops << endl;

        if(ops <= k) {
            r = m;
        } else {
            l = m + 1;
        }
    }

    cout << l << '\n';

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