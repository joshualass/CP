#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

void solve() {
    
    int n; cin >> n;
    string s; cin >> s;
    vector<int> vis(25);
    for(int i = 0; i < n; i++) {
        int j = (n - i - 1);
        int lo = min(s[i], s[j]), hi = max(s[i], s[j]);
        for(int i = lo; i < hi; i++) vis[i - 'a'] = 1;
    }

    cout << accumulate(vis.begin(), vis.end(), 0) << '\n';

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