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

// template<typename T>
// std::ostream& operator<<(std::ostream& os, const vector<T> v) {
//     // for(auto &x : v) os << x << " ";
//     // return os;
//     for(int i = 1; v.size() >= 1 << i; i++) {
//         for(int j = 1 << (i - 1); 1 << i > j; j++) {
//             // os << "i : " << i << " j : " << j << ' ';
//             os << v[j] << ' ';
//         }
//         os << '\n';
//     }
//     return os;
// }

template<typename T>
struct Tree {
    static constexpr T base = 0;
    vector<T> v;
    int n, size;
    T comb(T a, T b) { //change this when doing maximum vs minimum etc.
        return a + b;
    }
    Tree(int n = 0) {
        this->n = n; //max number of elements
        size = 1;
        while(size < n) size *= 2;
        v.assign(size * 2, 0);
    }
    void update(int pos, T val) { //update 0 indexed, assignment
        assert(pos < n && pos >= 0);
        int curr = pos + size;
        v[curr] = val;
        while(curr != 1) {
            if(curr & 1) { //handles non-communative operations
                v[curr / 2] = comb(v[curr ^ 1], v[curr]);
            } else {
                v[curr / 2] = comb(v[curr], v[curr ^ 1]);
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
        return comb(
            _query(idx * 2, currl, mid, targetl, targetr),
            _query(idx * 2 + 1, mid, currr, targetl, targetr)
        );
    }
    bool isLeaf(int idx) {
        return idx >= size;
    }
    bool cond_range(T query_val, T cur) {
        return cur >= query_val;
    }
    int find_first_range(int l, int r, T query_val) {
        T cur = base;
        return _find_first_range(1, 0, size, l, r, query_val, cur);
    }
    int _find_first_range(int idx, int cl, int cr, int tl, int tr, T qv, T &cur) {
        if(cr <= tl || cl >= tr) return -1; //no overlap here, cya
        if(isLeaf(idx)) {
            if(cond_range(qv, cur)) return -1; //already done, do not add more
            cur = comb(cur, v[idx]);
            if(cond_range(qv, cur)) { //done now, this is the earliest
                return idx - size;
            } else { //not done, more work to do
                return -1;
            }
        }
        if(cl >= tl && cr <= tr) { //complete overlap, have this so that the complexity of this algorithm is truly logn
            if(!cond_range(qv, comb(cur, v[idx]))) { //still bad, do not go down
                cur = comb(cur, v[idx]);
                return -1;
            }
        }
        int mid = (cl + cr) / 2;
        int try_left = _find_first_range(idx * 2, cl, mid, tl, tr, qv, cur);
        if(try_left != -1) return try_left;
        return _find_first_range(idx * 2 + 1, mid, cr, tl, tr, qv, cur);
    }
};

/*
general find first logic
just like a query, make sure there is some overlap
then see if there is anything good in interval to keep pursuing
if so, see if done if leaf else, try the greedy sides. 
*/

//TODO check that range properly works with tl and tr. only tested for tl = 0 and tr = n. 

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m; cin >> n >> m;
    vector<int> a(n), cnts(m + 1);
    for(int i = 0; i < n; i++) {
        cin >> a[i];
        cnts[a[i]]++;
    }
        
    vector<vector<int>> havecnt(n + 1);

    for(int i = 1; i <= m; i++) {
        havecnt[cnts[i]].push_back(i);
    }

    int q; cin >> q;
    vector<array<ll,2>> queries(q);
    for(int qq = 0; qq < q; qq++) {
        cin >> queries[qq][0];
        queries[qq][1] = qq;
    }

    sort(queries.begin(), queries.end());

    ll p = n + 1;
    int qp = 0;
    vector<ll> res(q, -1);

    while(qp < q && queries[qp][0] <= n) {
        auto [idx, id] = queries[qp++];
        res[id] = a[idx - 1];
    }

    Tree<int> tree(m + 1);
    int size = 0;

    for(int i = 0; i < n; i++) {
        for(int who : havecnt[i]) {
            tree.update(who, 1);
            size++;
        }

        // cout << "i : " << i << " tree" << endl;
        // cout << tree.v << endl;

        ll nx = p + size;
        while(qp < q && queries[qp][0] < nx) {
            auto [idx, id] = queries[qp++];
            // cout << "idx : " << idx << " id : " << id << endl;
            ll delta = idx - p + 1;
            ll val = tree.find_first_range(0, m + 1, delta);
            // cout << "delta : " << delta << " val : " << val << endl;
            res[id] = val;
        }

        p = nx;

    }

    while(qp < q) {
        auto [idx, id] = queries[qp++];
        ll add = (idx - p) % m;
        res[id] = add + 1;
    }

    // cout << res << '\n';
    for(ll x : res) cout << x << '\n';

    return 0;
}
