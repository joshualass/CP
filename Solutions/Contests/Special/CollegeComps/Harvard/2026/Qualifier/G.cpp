#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

template <typename T, std::size_t N>
std::ostream& operator<<(std::ostream& os, const std::array<T, N>& arr) {
    os << "[";
    for (std::size_t i = 0; i < N; ++i) {
        os << arr[i];
        if (i < N - 1) {
            os << ", ";
        }
    }
    os << "]";
    return os;
}

template<typename T>
ostream& operator<<(ostream& os, const vector<T> v) {
    for(auto x : v) os << x << " ";
    return os;
}

struct Info {

    ll res;
    ll g;
    vector<array<ll,2>> lefts, rights; // {gcd, length} length is bounded above by logn as it decreases
    ll length;

    Info() {
        res = 0, g = 0, length = 0;
        lefts.clear();
        rights.clear();
    }

};

ostream& operator<<(ostream& os, const Info info) {
    os << "res : " << info.res << " g : " << info.g << " lefts : " << info.lefts << " rights : " << info.rights << " length : " << info.length;
    return os;
}

struct Tree {
    typedef Info T;
    Info base;
    vector<T> v;
    int n, size;
    T f(T left, T right) { //change this when doing maximum vs minimum etc.
        if(left.length == 0) return right;
        if(right.length == 0) return left;
        Info ans;
        ans.res = max(left.res, right.res);
        for(auto [gleft, llen] : left.rights) {
            for(auto [gright, rlen] : right.lefts) {
                ans.res = max(ans.res, gcd(gleft, gright) * (llen + rlen));
            }
        }

        ans.g = gcd(left.g, right.g);

        ans.lefts = left.lefts;
        for(int i = 1; i < sz(ans.lefts); i++) {
            assert(ans.lefts[i-1][0] != ans.lefts[i][0]);
        }
        ll cur = left.g;
        for(auto [gleft, len] : right.lefts) {
            cur = gcd(cur, gleft);
            assert(ans.lefts.size());
            if(cur == ans.lefts.back()[0]) {
                ans.lefts.back()[1] = left.length + len;
            } else {
                // assert(ans.lefts.empty() || cur != ans.lefts.back()[0]);
                ans.lefts.push_back({cur, left.length + len});
            }
        }

        cur = right.g;
        ans.rights = right.rights;

        for(int i = 1; i < sz(ans.rights); i++) {
            // if(ans.rights[i-1][0] == ans.rights[i][0]) {
            //     cout << "left : " << left << endl;
            //     cout << "right : " << right << endl;
            //     cout << "ans rights : " << ans.rights << endl;
            // }
            assert(ans.rights[i-1][0] != ans.rights[i][0]);
        }



        for(auto [gright, len] : left.rights) {
            cur = gcd(cur, gright);
            assert(ans.rights.size());
            if(cur == ans.rights.back()[0]) {
                ans.rights.back()[1] = right.length + len;
            } else {
                assert(ans.rights.empty() || cur != ans.rights.back()[0]);
                ans.rights.push_back({cur, right.length + len});
            }
        }

        ans.length = left.length + right.length; 
        // assert(sz(ans.lefts) <= 32);
        // assert(sz(ans.rights) <= 32);
        // cout << "left : " << left << endl;
        // cout << "right : " << right << endl;
        // cout << "ans : " << ans << endl;
        return ans;
    }
    Tree(int n) {
        this->n = n; //max number of elements
        size = 1;
        while(size < n) size *= 2;
        Info def;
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

mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());
const int debug = 0;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q; 
    if(debug == 0) {
        cin >> n >> q;
    } else {
        n = 100, q = 10000;
    }

    Tree tree(n);

    auto get = [&](int x) -> Info {
        Info res;
        res.res = x;
        res.g = x;
        res.lefts = {{x, 1}};
        res.rights = {{x, 1}};
        res.length = 1;
        return res;
    };

    for(int i = 0; i < n; i++) {
        int x; 
        if(debug == 0) {
            cin >> x;
        } else {
            x = rng() % 1000000000 + 1;
        }

        Info info = get(x);
        tree.update(i, info);
    }

    for(int qq = 0; qq < q; qq++) {
        int type;
        if(debug == 0) {
            cin >> type;
        } else {
            type = rng() % 2 + 1;
        }
        if(type == 1) {
            int l, r; 
            if(debug == 0) {
                cin >> l >> r;
            } else {
                l = rng() % n + 1, r = rng() % n + 1;
                if(l > r) swap(l, r);
            }
            l--;
            Info res = tree.query(l, r);
            cout << res.res << '\n';
        } else {
            int i, v; 
            if(debug == 0) {
                cin >> i >> v;
            } else {
                i = rng() % n + 1;
                v = rng() % 1000000000 + 1;
            }
            i--;
            Info info = get(v);
            tree.update(i, info);
        }
    }

    return 0;
}
