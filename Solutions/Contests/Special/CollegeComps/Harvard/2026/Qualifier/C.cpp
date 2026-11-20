#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

void solve() {
    
    int n, r, c; cin >> n >> r >> c;
    if(n == 1) {
        cout << "0\n";
        return;
    }

    if(n <= 2 || n == 3 && r == 2 && c == 2) {
        cout << "-1\n";
    } else {
        int cnt = 0;
        if(r == 1 || r == n) cnt++;
        if(c == 1 || c == n) cnt++;
        if(cnt == 2) {
            cout << "1\n";
        } else if(cnt == 1 || n >= 5) {
            cout << "2\n";
        } else {
            cout << "3\n";
        }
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