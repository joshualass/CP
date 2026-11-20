#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

void solve() {
    
    int n; cin >> n;
    vector<int> a(n);
    for(int &x : a) {
        cin >> x;
        x--;
    }

    vector<int> b(n);
    for(int &x : b) cin >> x;

    int ops = 0;
    vector<int> vis(n);
    for(int i = 0; i < n; i++) {
        if(vis[i] == 0) {
            int cur = b[i];
            int p = i;
            int toggles = 0;
            int s = 0;
            while(vis[p] == 0) {
                // cout << "p : " << p << endl;
                vis[p] = 1;
                if(cur != b[p]) {
                    toggles++;
                }
                cur = b[p];
                p = a[p];
                // cout << "next p : " << p << endl;
                s++;
            }
            toggles++;
            ops += s - 1 + (toggles / 2);
        }
    }

    cout << ops << '\n';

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