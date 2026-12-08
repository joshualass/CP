#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

void solve() {
    
    int n, m; cin >> n >> m;
    vector<string> a(n);
    for(auto &x : a) cin >> x;

    int ok = 1;

    auto check = [&](int lo, int hi) -> void {
        vector<int> prev = {-1};
        for(int i = lo + 1; i <= hi; i++) {
            vector<int> nx;
            for(int j = 0; j < m; j++) {
                if(a[i][j] == '1' && a[i-1][j] == '1') {
                    int f = 0;
                    for(int x : prev) {
                        if(x != j) {
                            f = 1;
                            break;
                        }
                    }
                    if(f) nx.push_back(j);
                }
            }
            swap(prev, nx);
            if(prev.empty()) ok = 0;
        }
    };

    int p = -1;
    for(int i = 0; i < n; i++) {
        if(count(a[i].begin(), a[i].end(), '1') & 1) {
            if(p == -1) {
                p = i;
            } else {
                check(p, i);
                p = -1;
            }
        }
    }

    if(p != -1) ok = 0;

    cout << (ok ? "YES" : "NO") << '\n';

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