#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

void solve() {
    
    int l, a, b; cin >> l >> a >> b;
    vector<int> v1(l), v2(l);

    auto visit = [](vector<int> &v, int d) -> void {
        int cur = 0;
        while(v[cur] == 0) {
            v[cur] = 1;
            cur = (cur + d) % sz(v);
        }
    };

    visit(v1, a);
    visit(v2, b);

    int cnt = 0;
    for(int i = 0; i < l; i++) {
        cnt += v1[i] && v2[i];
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