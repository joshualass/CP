#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());

template<typename T>
ostream& operator<<(ostream& os, const vector<T> v) {
    for(auto x : v) os << x << " ";
    return os;
}

ll binexp(ll base, ll power, ll mod) {
    ll ans = 1;
    while(power != 0) {
        if(power & 1) {
            ans = ans*base%mod;
        }
        base = base*base%mod;
        power >>= 1;
    }
    return ans;
}

ll check(vector<ll> a) {
    ll res = 1;
    int n = sz(a);
    for(int i = 0; i < n; i++) {
        for(int j = i + 1; j < n; j++) {
            res = res * abs(a[i] - a[j]) % n;
        }
    }
    return res;
}

void solve() {
    
    int n; 
    cin >> n;
    // n = rng() % 10 + 1;

    vector<int> cnts(n);
    vector<ll> a(n);
    for(int i = 0; i < n; i++) {
        int x; 
        cin >> x;
        // x = rng() % 1000000000 + 1;
        cnts[x % n]++;
        a[i] = x;
    }

    ll ans;

    if(count(cnts.begin(), cnts.end(), 1) == n) {
        ll res = 1;
        for(ll base = 1; base < n; base++) {
            res = res * binexp(base, n - base, n) % n;
        }
        ans = res;
    } else {
        ans = 0;
    }

    cout << ans << '\n';

    if(ans != check(a)) {
        cout << n << endl;
        cout << a << endl;
        cout << "fast : " << ans << endl;
        cout << "slow : " << check(a) << endl;
        assert(ans == check(a));
    }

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