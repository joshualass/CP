#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

vector<int> find_minimal_path(vector<vector<int>> grid) {

    int r = grid.size(), c = grid[0].size();
    vector<array<int,2>> coords(r * c);
    for(int i = 0; i < r; i++) {
        for(int j = 0; j < c; j++) {
            coords[grid[i][j]] = {i, j};
        }
    }

    vector<vector<int>> reach(r, vector<int>(c, 1));

    auto prune_ur = [&](int sr, int sc) -> void {
        if(!(0 <= sr && sr < r && 0 <= sc && sc < c)) return;
        for(int col = sc; col < c; col++) {
            if(reach[sr][col] == 0) break;
            for(int row = sr; sr >= 0; sr--) {
                if(reach[row][col] == 0) break;
                reach[row][col] = 0;
            }
        }
    };

    auto prune_ll = [&](int sr, int sc) -> void {
        if(!(0 <= sr && sr < r && 0 <= sc && sc < c)) return;
        for(int col = sc; col >= 0; col--) {
            if(reach[sr][col] == 0) break;
            for(int row = sr; row < r; row++) {
                if(reach[row][col] == 0) break;
                reach[row][col] = 0;
            }
        }
    };

    for(int i = 0; i < r * c; i++) {
        auto [row, col] = coords[i];
        if(reach[row][col]) {
            //do our process 
            prune_ur(row - 1, col + 1);
            prune_ll(row + 1, col - 1);
        }
    }

    //construct path
    vector<int> path;
    int cur_row = 0, cur_col = 0;
    while(1) {

        path.push_back(grid[cur_row][cur_col]);
        if(cur_row + cur_col + 2 == r + c) break; 
        //try going down
        if(cur_row + 1 < r && reach[cur_row][cur_col]) {
            cur_row++;
        } else {
            cur_col++;
        }

        assert(cur_row < r && cur_col < c && reach[cur_row][cur_col]);

    }

    return path;

}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    

    return 0;
}
