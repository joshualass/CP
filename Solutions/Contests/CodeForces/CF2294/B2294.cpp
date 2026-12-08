#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

void solve() {
    
    ll x, k; cin >> x >> k;
    ll lo = (k + 1) / 2 + (k / 2) * 2;
    ll hi = (k + 1) / 2 * 3 + (k / 2) * 2;

    cout << (lo <= x && x <= hi ? "YES" : "NO") << '\n';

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