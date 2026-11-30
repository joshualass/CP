#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

// void solve() {
    
//     int x, y, m; cin >> x >> y >> m;
//     string s; cin >> s;
//     int res = 0;
//     vector<vector<int>> reach(101, vector<int>(101));
//     reach[x][y] = 1;

//     auto rm = [&]() -> void {
//         for(int i = 0; i < 101; i++) {
//             for(int j = 0; j < 101; j++) {
//                 if(reach[i][j]) res = max(res, i + j);
//             }
//         }
//     };

//     rm();

//     for(char c : s) {
//         vector<vector<int>> nx(101, vector<int>(101));
//         for(int i = 0; i < 101; i++) {
//             for(int j = 0; j < 101; j++) {
//                 if(reach[i][j]) {
//                     if(c == '+') {
//                         if(j && j + 1 < 101) {
//                             nx[i][j+1] = 1;
//                         }
//                         if(i && j + 1 < 101) {
//                             nx[i-1][j+1] = 1;
//                         }
//                     } else {
//                         if(i) {
//                             nx[i-1][j] = 1;
//                         }
//                         if(j && i + 1 < 101) {
//                             nx[i+1][j-1] = 1;
//                         }
//                     }
//                 }
//             }
//         }
//         reach = nx;
//         rm();
//     }

//     cout << res << '\n';

// }

void solve() {
    int n; cin >> n;
    string spell = "+--";
    for(int i = 0; i < 300; i++) cout << spell;
    cout << endl;
    int k; cin >> k;
    k = (k + 2) / 3;
    cout << n + k << endl;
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