#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

void solve() {
    
    ll n, k, p; cin >> n >> k >> p;
    vector<ll> a(n);
    for(ll &x : a) cin >> x;
    sort(a.rbegin(), a.rend());
    ll sum = 0, res = n / k * p;
    for(int i = 0; i < n; i++) {
        sum += a[i];
        res = max(res, sum + (n - i - 1) / k * p);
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