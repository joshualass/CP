#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, l, r; cin >> n >> l >> r;
    string s; cin >> s;
    vector<vector<int>> p(26, vector<int>(n + 1));

    for(int i = 0; i < n; i++) {
        p[s[i] - 'a'][i + 1]++;
        for(int j = 0; j < 26; j++) {
            p[j][i + 1] += p[j][i];
        }
    }

    ll res = 0;
    for(int i = 0; i < n; i++) {
        int who = s[i] - 'a';
        int sub = max(0, i - r), add = max(0, i - l + 1);
        res += p[who][add] - p[who][sub];
    }

    cout << res << '\n';

    return 0;
}
