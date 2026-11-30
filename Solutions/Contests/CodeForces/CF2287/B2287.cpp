#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

void solve() {
    
    int n; cin >> n;
    vector<ll> a(n);
    for(ll &x : a) cin >> x;

    ll lo = 1, hi = 1e15;
    while(lo != hi) {
        ll m = (lo + hi) / 2;
        int x = n, y = -1;
        ll s = 0;
        for(int i = n - 1; i >= 0; i--) {
            s += a[i];
            if(s <= m) x = i;
        }
        s = 0;
        for(int i = 0; i < n; i++) {
            s += a[i];
            if(s <= m) y = i;
        }
        int ok = x <= y;
        if(ok) {
            s = 0;
            for(int i = 0; i < x; i++) s += a[i];
            for(int i = y + 1; i < n; i++) s += a[i];
            if(s > m) ok = 0;
        }
        if(ok) {
            hi = m;
        } else {
            lo = m + 1;
        }
    }

    cout << lo << '\n';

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