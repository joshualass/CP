#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

void solve() {
    
    int n; cin >> n;
    vector<array<ll,2>> a(n);
    for(auto &x : a) cin >> x[0];
    for(auto &x : a) cin >> x[1];

    vector<ll> dp(n + 1);
    for(int i = n - 1; i >= 0; i--) {
        dp[i] = max(a[i][0] - a[i][1] + dp[i+1], -dp[i+1]);
    }

    if(dp[0] == 0) {
        cout << "Draw\n";
    } else {
        cout << (dp[0] > 0 ? "Sunny" : "Aubrey") << '\n';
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