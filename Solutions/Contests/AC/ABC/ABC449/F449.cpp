#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()
const int inf = 1e9;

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

// T - query val, D - lazy change
template<typename T, typename D>
struct Lazy {
    static constexpr T qn = {inf, 0}; // query neutral, when we query, doing the operation with this value won't change our query
    static constexpr D ln = 0; //lazy neutral, applying this value to its node will not change its value
    vector<T> v;      //stores values at each index we are querying for
    vector<D> lazy;   //stores lazy update values
    int n, size;
    //if OJ is not up to date, remove all occurrences of ln
    Lazy(int n = 0, T def = qn) {
        this->n = n;
        this->size = 1;
        while(size < n) size *= 2;
        v.resize(size * 2);
        lazy.assign(size * 2, ln);
        build(vector<T>(n, def));
    }
    Lazy(vector<T> a) {
        this->n = sz(a);
        this->size = 1;
        while(size < n) size *= 2;
        v.resize(size * 2);
        lazy.assign(size * 2, ln);
        build(a);
    } 
    void build(vector<T> a) {
        for(int i = 0; i < a.size(); i++) v[i + size] = a[i];
        for(int i = size - 1; i >= 1; i--) {
            v[i] = query_comb(v[i * 2], v[i * 2 + 1]);
        }
    }
    bool isLeaf(int node) {return node >= size;}
    T query_comb(T val1, T val2) {//update this depending on query type
        if(val1[0] == val2[0]) {
            return {val1[0], val1[1] + val2[1]};
        }
        return min(val1, val2);
    }
    //how we combine lazy updates to lazy
    void lazy_comb(int node, D val) {//update this depending on update type. how do we merge the lazy changes?
        lazy[node] += val;
    }
    void main_comb(int node, int size) {//update this depending on query type, how does the lazy value affect value at v for the query?
        v[node][0] += lazy[node];
    }
    void push_lazy(int node, int size) {
        main_comb(node, size); //push lazy change to current node
        if(!isLeaf(node)) {
            lazy_comb(node * 2, lazy[node]);
            lazy_comb(node * 2 + 1, lazy[node]);
        }
        lazy[node] = ln;
    }
    void update(int l, int r, D val) { //[l,r)
        _update(1,0,size,l,r, val);
    }
    void _update(int node, int currl, int currr, int &targetl, int &targetr, D val) {
        if (currl >= targetr || currr <= targetl) return;
        push_lazy(node, currr - currl);
        if(currl >= targetl && currr <= targetr) { //complete overlap
            lazy_comb(node, val); //we apply the lazy change to this node, then update this node.
        } else { //partial overlap, should never be a leaf, otherwise it'd fall under previous categories 
            int mid = (currl + currr) / 2;
            _update(node * 2, currl, mid, targetl, targetr, val);
            _update(node * 2 + 1, mid, currr, targetl, targetr, val);
            push_lazy(node * 2, (currr - currl) / 2);
            push_lazy(node * 2 + 1, (currr - currl) / 2);
            v[node] = query_comb(v[node * 2], v[node * 2 + 1]);
        }
    }
    T query(int l, int r) { // [l,r)
        return _query(1,0,size,l,r);
    }
    T _query(int node, int currl, int currr, int &targetl, int &targetr) { //[l,r)
        if(currr <= targetl || currl >= targetr) return qn; 
        push_lazy(node, currr-currl); //make pushes necessary before getting value, we always check for 2 cases
        if(currl >= targetl && currr <= targetr) { //complete overlap
            return v[node];
        } else {
            int mid = (currl + currr) / 2;
            return query_comb(
                _query(node * 2, currl, mid, targetl, targetr),
                _query(node * 2 + 1, mid, currr, targetl, targetr)
            );
        }
    }
};

template<typename T>
void eraseduplicates(vector<T> &a) {
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int H, W, h, w, n; cin >> H >> W >> h >> w >> n;
    map<int, vector<array<int,3>>> events;
    vector<int> vis;
    vis.push_back(0);
    vis.push_back(W - (w - 1));
    for(int i = 0; i < n; i++) {
        int r, c; cin >> r >> c;
        r--; c--;
        int start = max(0, r - (h - 1)), end = min(H - (h - 1), r + 1);
        int sc = max(0, c - (w - 1)), ec = min(W - (w - 1), c + 1);
        events[start].push_back({sc, ec, 1});
        events[end].push_back({sc, ec, -1});
        // cout << "i : " << i << " start : " << start << " end : " << end << " sc : " << sc << " se : " << ec << endl;
        vis.push_back(sc);
        vis.push_back(ec);
    }

    eraseduplicates(vis);
    // cout << "vis : " << vis << endl;
    vector<array<int,2>> a;
    for(int i = 1; i < sz(vis); i++) {
        a.push_back({0, vis[i] - vis[i - 1]});
    }

    // cout << "a : " << a << endl;

    events[H - h + 1].push_back({});
    int ph = 0;

    Lazy<array<int,2>, int> lazy(a);
    ll res = 0;

    // cout << "res : " << res << endl;

    for(auto [r, es] : events) {
        auto [lo, cnt] = lazy.query(0, sz(a));
        ll distance = r - ph;
        // cout << "lo : " << lo << " cnt : " << cnt << endl;
        ll count = 0;
        if(lo == 0) {
            count = cnt;
        }
        // cout << "distance : " << distance << " count : " << count << endl;
        res += distance * count;
        for(auto [lo, hi, delta] : es) {
            int l = lower_bound(vis.begin(), vis.end(), lo) - vis.begin();
            int r = lower_bound(vis.begin(), vis.end(), hi) - vis.begin();
            // cout << "l : " << l << " r : " << r << " delta : " << delta << endl;
            lazy.update(l, r, delta);
        }
        ph = r;
    }

    cout << res << '\n';

    return 0;
}
