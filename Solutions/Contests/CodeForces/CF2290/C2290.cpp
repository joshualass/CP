#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

template<typename T>
ostream& operator<<(ostream& os, const vector<T> v) {
    for(auto x : v) os << x << " ";
    return os;
}

void solve() {
    
    int n; cin >> n;
    vector<int> a(n);
    for(int &x : a) cin >> x;
    sort(a.rbegin(), a.rend());
    vector<int> left, right;
    for(int i = 0; i < n; i++) {
        if(i % 2 == 0) {
            left.push_back(a[i]);
        } else {
            right.push_back(a[i]);
        }
    }

    reverse(left.begin(), left.end());
    vector<int> res = left;
    res.insert(res.end(), right.begin(), right.end());

    int cnt = 0;

    auto gc = [&]() -> void {
        int p = -1;
        for(int x : res) {
            if(x > p) cnt++;
            p = x;
        }
    };

    gc();
    reverse(res.begin(), res.end());
    gc();

    if(count(res.begin(), res.end(), *max_element(res.begin(), res.end())) == 1) cnt--;

    cout << cnt << '\n' << res << '\n';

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