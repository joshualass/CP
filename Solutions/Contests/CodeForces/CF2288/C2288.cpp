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
    
    int n, x; cin >> n >> x;
    vector<int> a(n);
    for(int &y : a) {
        cin >> y;
        y = (y + x - 1) / x;
    }

    sort(a.begin(), a.end());
    a.pop_back();
    int p = a.back(), c = 0;
    for(int i = n - 2; i >= 0; i--) {
        if(a[i] <= p) {
            p--;
            c++;
        }
    }

    // cout << "a : " << a << " c : " << c << endl;

    cout << a.back() - c << '\n';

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