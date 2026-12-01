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

void solve() {
    
    ll n, k; cin >> n >> k;
    vector<ll> a(n);
    for(ll &x : a) cin >> x;
    sort(a.rbegin(), a.rend());

    ll res = 0;
    for(int i = 2; i <= n; i *= 2) {
        vector<ll> b;
        for(int j = 0; j < i / 2; j++) {
            b.push_back(a[j]);
        }
        for(int j = 0; j < i / 2; j++) {
            b.push_back(a[n - i / 2 + j]);
        }
        // cout << "i : " << i << " b : " << b << endl;
        ll score = 0;
        while(sz(b) > 1) {
            ll rounds = sz(b) / 2;
            for(int i = 0; i < rounds; i++) {
                score += b[i];
                score -= b[i + rounds];
            }
            for(int i = 0; i < rounds; i++) b.pop_back();
            score -= k * rounds;
        }
        res = max(res, score);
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