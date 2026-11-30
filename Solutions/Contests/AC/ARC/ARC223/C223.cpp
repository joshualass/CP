#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

/*
editorialing noobie. gg
*/

mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());

template<typename T>
ostream& operator<<(ostream& os, const vector<T> v) {
    for(auto x : v) os << x << " ";
    return os;
}

ll binexp(ll base, ll power, ll mod) {
    ll ans = 1;
    while(power != 0) {
        if(power & 1) {
            ans = ans*base%mod;
        }
        base = base*base%mod;
        power >>= 1;
    }
    return ans;
}

ll check(vector<ll> a) {
    ll res = 1;
    int n = sz(a);
    for(int i = 0; i < n; i++) {
        for(int j = i + 1; j < n; j++) {
            res = res * abs(a[i] - a[j]) % n;
        }
    }
    return res;
}

void fft(vector<complex<double>>& a) {
    int n = a.size(), L = 31 - __builtin_clz(n);
    static vector<complex<long double>> R(2, 1);
    static vector<complex<double>> rt(2, 1);  // (^ 10% faster if double)
    for (static int k = 2; k < n; k *= 2) {
        R.resize(n);
        rt.resize(n);
        auto x = polar(1.0L, acos(-1.0L) / k);
        for (int i = k; i < 2 * k; i++) 
            rt[i] = R[i] = i & 1 ? R[i / 2] * x : R[i / 2];
    }
    vector<int> rev(n);
    for (int i = 0; i < n; i++) 
        rev[i] = (rev[i / 2] | (i & 1) << L) / 2;
    for (int i = 0; i < n; i++) 
        if (i < rev[i]) swap(a[i], a[rev[i]]);
    for (int k = 1; k < n; k *= 2) 
        for (int i = 0; i < n; i += 2 * k) 
            for (int j = 0; j < k; j++) {
                // complex<double> z = rt[j + k] * a[i + j + k]; // (25% faster if hand-rolled)  /// include-line
                auto x = (double*)&rt[j + k], y = (double*)&a[i + j + k];  /// exclude-line
                complex<double> z(x[0] * y[0] - x[1] * y[1], x[0] * y[1] + x[1] * y[0]);  /// exclude-line
                a[i + j + k] = a[i + j] - z;
                a[i + j] += z;
            }
}

vector<double> conv(const vector<double>& a, const vector<double>& b) {
    if (a.empty() || b.empty()) return {};
    vector<double> res(a.size() + b.size() - 1);
    int L = 32 - __builtin_clz(res.size()), n = 1 << L;
    vector<complex<double>> in(n), out(n);
    copy(a.begin(), a.end(), in.begin());
    for (int i = 0; i < b.size(); i++) 
        in[i].imag(b[i]);
    fft(in);
    for (complex<double>& x : in) 
        x *= x;
    for (int i = 0; i < n; i++) 
        out[i] = in[-i & (n - 1)] - conj(in[i]);
    fft(out);
    for (int i = 0; i < res.size(); i++) 
        res[i] = imag(out[i]) / (4 * n);
    return res;
}

const int T = 1000;

struct Tree {
    typedef ll T;
    static constexpr T base = {};
    vector<T> v;
    int n, size;
    T f(T a, T b) { //change this when doing maximum vs minimum etc.
        return a + b;
    }
    Tree(int n, T def = base) {
        this->n = n; //max number of elements
        size = 1;
        while(size < n) size *= 2;
        v.assign(size * 2, def);
    }
    Tree(vector<T> a) {
        this->n = sz(a); //max number of elements
        size = 1;
        while(size < n) size *= 2;
        v.resize(size * 2);
        assert(n == sz(a));
        for(int i = 0; i < n; i++) {
            v[i + size] = a[i];
        }
        for(int i = size - 1; i >= 1; i--) {
            v[i] = f(v[i * 2], v[i * 2 + 1]);
        }
    }
    void update(int pos, T val) { //update 0 indexed, assignment
        assert(pos < n && pos >= 0);
        int curr = pos + size;
        v[curr] = val;
        while(curr != 1) {
            if(curr & 1) { //handles non-communative operations
                v[curr / 2] = f(v[curr ^ 1], v[curr]);
            } else {
                v[curr / 2] = f(v[curr], v[curr ^ 1]);
            }
            curr /= 2;
        }
    }
    T at(int idx) {
        assert(idx >= 0 && idx < n);
        return v[idx + size];
    }
    T query(int l, int r) {//queries in range [l,r)
        return _query(1,0,size,l,r);
    }
    T _query(int idx, int currl, int currr, int &targetl, int &targetr) {
        if(currr <= targetl || currl >= targetr) return base;
        if(currl >= targetl && currr <= targetr) return v[idx];
        int mid = (currl + currr) / 2;
        return f(
            _query(idx * 2, currl, mid, targetl, targetr),
            _query(idx * 2 + 1, mid, currr, targetl, targetr)
        );
    }
};

void solve() {
    int n; cin >> n;
    vector<int> a(n);
    for(int &x : a) cin >> x;
    sort(a.begin(), a.end());
    for(int &x : a) x %= n;

    int inv = 0;
    Tree tree(n);
    ll res = 1;
    for(int i = 0; i < n; i++) {
        inv ^= tree.query(a[i] + 1, n) & 1;
        if(tree.at(a[i])) res = 0;
        tree.update(a[i], 1);
    }

    for(int i = 1; i < n; i++) {
        res = (res * binexp(i, n - i, n)) % n;
    }

    if(inv) res = (-res + n) % n;
    cout << res << '\n';

}

// void solve() {
    
//     int n; 
//     cin >> n;

//     vector<int> p(n);
//     for(int &x : p) cin >> x;

//     sort(p.begin(), p.end());
//     for(int &x : p) x %= n;
    
//     // cout << "p : " << p << endl;

//     vector<int> cnts(n);
    
//     auto dfs = [&](auto self, int l, int r) -> void {
//         if(l + T >= r) {
//             for(int i = l; i < r; i++) {
//                 for(int j = i + 1; j < r; j++) {
//                     cnts[(p[j] - p[i] + n) % n]++;
//                 }
//             }
//             return;
//         }
//         vector<double> a(n), b(n);
//         int m = (l + r) / 2;
//         for(int i = l; i < m; i++) {
//             a[(n - p[i]) % n]++;
//         }
//         for(int i = m; i < r; i++) {
//             b[p[i]]++;
//         }
//         vector<double> res = conv(a, b);
//         // cout << "l : " << l << " r : " << r << " res : " << res << endl;
//         for(int i = 0; i < sz(res); i++) {
//             cnts[i % n] += llround(res[i]);
//         }
//         self(self, l, m);
//         self(self, m, r);
//     };

//     dfs(dfs, 0, n);
//     ll res = 1;
//     for(int i = 0; i < n; i++) {
//         res = (res * binexp(i, cnts[i], n)) % n;
//     }

//     // cout << "cnts : " << cnts << endl;

//     cout << res << '\n';

// }

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int casi; cin >> casi;
    for(int i = 0; i < casi; i++) {

        solve();
    }

    return 0;
}