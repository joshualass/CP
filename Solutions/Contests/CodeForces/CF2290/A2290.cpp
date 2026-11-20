#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

void solve() {
    
    array<int,3> a;
    for(int &x : a) cin >> x;
    sort(a.begin(), a.end());

    cout << (a[0] + 1 == a[1] && a[1] + 1 == a[2] ? "YES" : "NO") << '\n';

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