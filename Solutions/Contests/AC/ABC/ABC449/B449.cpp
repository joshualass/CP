#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int h, w, q; cin >> h >> w >> q;
    for(int qq = 0; qq < q; qq++) {
        int type; cin >> type;
        if(type == 1) {
            int r; cin >> r;
            cout << w * r << '\n';
            h -= r;
        } else {
            int c; cin >> c;
            cout << h * c << '\n';
            w -= c;
        }
    }

    return 0;
}
