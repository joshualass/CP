#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()
const ld pi = acos(-1);

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n; cin >> n;
    cout << fixed << setprecision(10) << n * n * pi / 4 << '\n';

    return 0;
}
