#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

void solve() {
    
    int n; cin >> n;
    for(int ops = 1; ops <= 244; ops++) {
        for(int build = 0; build <= ops; build++) {
            int rem = ops - build;
            int start = 1 + build;
            if(rem > start) continue;

            int damage = (start + (start - (rem - 1))) * rem / 2;
            if(damage >= n) {
                cout << ops << '\n';
                return;
            }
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