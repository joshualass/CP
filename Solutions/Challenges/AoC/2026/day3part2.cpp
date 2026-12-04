#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    clock_t tStart = clock();

    int n = 141;

    vector<string> a(n);
    for(auto &x : a) cin >> x;

    int m = sz(a[0]);
    int res = 0;

    cout << "n : " << n << " m : " << m << endl;

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            for(int dx = 1; i + dx < n ; dx++) {
                for(int dy = 0; j + dy < n; dy++) {
                    if(dx == 0 && dy == 0) continue;
                    int ok = 1;
                    int x = dx, y = dy, ci = i, cj = j;
                    for(int k = 0; k < 4; k++) {
                        if(0 <= ci && ci < n && 0 <= cj && cj < n && a[ci][cj] == '#') {

                        } else {
                            ok = 0;
                            break;
                        }
                        ci += x;
                        cj += y;
                        swap(x, y);
                        x *= -1;
                    }

                    // if(ok) {
                    //     cout << "i : " << i << " j : " << j << endl;
                    //     cout << "dx : " << dx << " dy : " << dy << endl;
                    // }
                    res += ok;
                }
            }
        }
    }

    cout << res << '\n';

    printf("Time taken: %.2fs\n", (double)(clock() - tStart)/CLOCKS_PER_SEC);

    return 0;
}
