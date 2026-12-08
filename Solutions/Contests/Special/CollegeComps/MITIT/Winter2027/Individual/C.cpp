#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()
const int inf = 1e9;

void solve() {
    
    ll n, s, k, d; cin >> n >> s >> k >> d;
    vector<array<ll,2>> a(n);
    for(auto &x : a) for(auto &y : x) cin >> y;
    sort(a.begin(), a.end());

    vector<vector<int>> minops(n, vector<int>(n + 1, inf)); //ops needed for [l, r)

    //compute 2 ops
    for(int i = 0; i < n; i++) {
        for(int j = i; j < n; j++) {
            ll dis = a[j][0] - a[i][0];
            if(dis <= 2 * s * d) {
                minops[i][j+1] = 2;
            }
        }
    }

    //compute 1 ops
    for(int i = 0; i < n; i++) {
        for(int j = i; j < n; j++) {
            if(j > i) {
                if(a[j][0] + a[j][1] * d <= a[i][0] + s * d) {

                } else {
                    break;
                }
            }
            minops[i][j+1] = 1;
        }
    }

    for(int i = 0; i < n; i++) {
        for(int j = i; j >= 0; j--) {
            if(j < i) {
                if(a[i][0] - s * d <= a[j][0] - a[j][1] * d) {

                } else {
                    break;
                }
            }
            minops[j][i+1] = 1;
        }
    }

    vector<int> dp(n + 1, inf);
    dp[0] = 0;

    for(int i = 1; i <= n; i++) {
        int lo_ops = inf;
        for(int j = 0; j < n; j++) {
            lo_ops = min(lo_ops, minops[j][i]);
            dp[i] = min(dp[i], dp[j] + lo_ops);
        }
    }

    cout << (dp[n] <= k ? "YES" : "NO") << '\n';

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