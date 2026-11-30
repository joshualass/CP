#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

const int N = 100;

void glean() {
    vector<vector<int>> a(N + 1, vector<int>(N + 1));
    for(int i = 1; i <= N; i++) {
        a[i][1] = 1;
    }
    for(int i = 2; i <= N; i++) {
        for(int j = 1; j <= N; j++) {
            for(int k = 1; k < j; k++) {
                if(gcd(j, k) == 1) {
                    a[j][i] ^= a[k][i-1];
                }
            }
        }
    }
    for(int i = 1; i <= N; i++) {
        // for(int x : a[i]) cout << x;
        for(int j = 0; j <= i; j++) cout << a[i-j][j];
        cout << " i : " << i << "\n";
    }
}

void solve() {
    
    

}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    glean();

    int casi; cin >> casi;
    for(int i = 0; i < casi; i++) {

        solve();
    }

    return 0;
}