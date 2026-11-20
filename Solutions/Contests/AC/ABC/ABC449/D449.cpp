#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int l, r, d, u; cin >> l >> r >> d >> u;

    ll res = 0;

    auto addpt = [&](int x, int y) -> void {
        if(l <= x && x <= r && d <= y && y <= u) res++;
    };

    auto addvert = [&](int x, int ylow, int yhi) -> void {
        if(l <= x && x <= r) {
            ylow = max(ylow, d);
            yhi = min(yhi, u);
            res += max(0, 1 + yhi - ylow);
        }
    };

    auto addhor = [&](int y, int xlo, int xhi) -> void {
        if(d <= y && y <= u) {
            xlo = max(xlo, l);
            xhi = min(xhi, r);
            res += max(0, 1 + xhi - xlo);
        }
    };

    addpt(0, 0);

    // cout << res << endl;

    for(int i = 2; i <= 1e6; i += 2) {
        for(int mulx = -1; mulx <= 1; mulx += 2) {
            for(int muly = -1; muly <= 1; muly += 2) {
                addpt(i * mulx, i * muly);
            }
        }

        addvert(i, -i + 1, i - 1);
        addvert(-i, -i + 1, i - 1);
        addhor(i, -i + 1, i - 1);
        addhor(-i, -i + 1, i - 1);
    }

    cout << res << '\n';

    return 0;
}
