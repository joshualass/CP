#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

void solve() {
    
    ll a, x, k; cin >> a >> x >> k;
    k++;
    ll l = 0, r = 30 * (k + 1);



    while(l != r) {
        ll m = (l + r + 1) / 2;

        ll marls = a + x * m;
        ll base = m / k, rem = m % k;

        ll dis = rem * ((1LL << (base + 1)) - 1) + (k - rem) * ((1LL << base) - 1);
        if(dis < marls) {
            l = m;
        } else {
            r = m - 1;
        }
    }

    cout << a + x * l << '\n';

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