#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

bool issquare(ll x) {
    ll y = sqrt(x);
    while(y * y < x) y++;
    while(y * y > x) y--;
    return y * y == x;
}

set<ll> sqs;

void solve() {
    
    ll l, r; cin >> l >> r;

    ll res = LLONG_MAX;

    ll i = *sqs.lower_bound(l);
    res = min(res, max(1LL, i - r + 1));

    if(l + 2 <= r) res = min(res, 3LL);

    cout << res << '\n';

}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    for(ll i = 1; i * i <= 2e9; i++) sqs.insert(i * i);

    int casi; cin >> casi;
    for(int i = 0; i < casi; i++) {

        solve();
    }

    return 0;
}