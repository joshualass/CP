#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

void solve() {
    
    int n; cin >> n;
    vector<int> a(n);
    for(int &x : a) cin >> x;

    int res = 0;
    for(int i = 0; i < n; i++) {
        int mx = 0, cnt = 0;
        for(int j = i; j < n; j++) {
            if(a[j] == mx) {
                cnt++;
            } else if(a[j] > mx) {
                mx = a[j];
                cnt = 1;
            }
            if(cnt * 2 >= (j - i + 1)) {
                res = max(res, j - i + 1);
            }
        }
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