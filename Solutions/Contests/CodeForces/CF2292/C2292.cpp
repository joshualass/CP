#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

void solve() {
    
    int n; cin >> n;
    string s; cin >> s;
    int bad = 1;
    for(int i = 1; i < n; i++) {
        if(s[i] == s[i-1]) bad = 0;
    }
    if(n & 1) bad = 1;

    cout << (bad ? "NO" : "YES") << '\n';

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