#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

void solve() {
    
    int n, m; cin >> n >> m;
    string s; cin >> s;

    map<string, array<int,3>> ss;

    for(int i = 0; i < n; i++) {
        string t; cin >> t;
        for(int len = 2; len <= 3; len++) {
            for(int j = 0; j + len <= m; j++) {
                ss[t.substr(j, len)] = {j, j + len, i};
            }
        }
    }   

    vector<array<int,3>> dp(m + 1, {-2, -2, -2});

    auto dfs = [&](auto self, int i) -> array<int,3> {
        if(dp[i] == {-2,-2,-2}) {
            if(i == m) {
                dp[i]
            }
            for(int len = 2; len <= 3; len++) {
                if(i + len <= m) {
                    self(self, i + )
                }
            }
        }
        return dp[i];
    };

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