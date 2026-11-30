#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

void solve() {
    
    int n, k; cin >> n >> k;
    vector<int> a(n);
    for(int &x : a) cin >> x;

    map<int,int> m;
    int cnt = 0;
    for(int i = 0; i < n; i++) {
        m[a[i]]++;
        if(i >= n - k) {
            cnt += sz(m) == 1;
            int rem = a[i - (n - k)];
            m[rem]--;
            if(m[rem] == 0) m.erase(rem);
        }
    }

    cout << cnt << '\n';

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