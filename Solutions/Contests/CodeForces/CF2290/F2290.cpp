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
    
    int n; cin >> n;
    vector<int> vis(n);
    vector<int> res(n);
    int ok = 1;

    for(int i = 0; i < n; i++) {
        int x; cin >> x;
        x += n - 1 - i;
        if(0 <= x && x < n && vis[x] == 0) {
            vis[x] = 1;
            // res.push_back(x + 1);
            res[x] = i + 1;
        } else {
            ok = 0;
        }
    }

    if(ok) {
        cout << res << '\n';
    } else {
        cout << "-1\n";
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