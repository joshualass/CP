#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (ld) (x).size()

/*
1
8
1 2 4 8 1 32 44 88
*/

ld eps = 1e-9;

template<typename T>
ostream& operator<<(ostream& os, const vector<T> v) {
    for(auto x : v) os << x << " ";
    return os;
}

void solve() {
    
    ld n; cin >> n;
    vector<ld> h(n);
    for(ld &x : h) {
        cin >> x;
        x *= 4;
    }

    vector<ld> workleft(n), workright(n);

    auto checkangle = [&](ld a, ld c, ld b) -> ld {
        ld lhs = (h[c] - h[a]) * (b - a), rhs = (h[b] - h[a]) * (c - a);
        return rhs > lhs;
    };

    auto get_left = [&](ld idx, ld work = 0) -> ld {
        // cout << "get left idx : " << idx << endl;
        ld res = 0;
        ld best = -1;
        for(ld i = idx + 1; i < n; i++) {
            if(best == -1 || checkangle(idx, best, i)) {
                // cout << "found at i : " << i << endl;
                best = i;
                res++;
            }
            if(work) {
                workleft[i] += res;
            }
        }
        return res;
    };

    auto get_right = [&](ld idx, ld work = 0) -> ld {
        ld res = 0;
        ld best = -1;
        // cout << "idx : " << idx << " h : " << h << endl;
        for(ld i = idx - 1; i >= 0; i--) {
            if(best == -1 || checkangle(i, best, idx)) {
                best = i;
                res++;
            }
            if(work) {
                workright[i] += res;
            }
        }
        // cout << "answer : " << res << endl;
        return res;
    };

    vector<ld> starts(n);
    for(ld i = 0; i < n; i++) {
        starts[i] = get_left(i);
        // cout << "i : " << i << " s[i] : " << starts[i] << endl;
    }

    ld sum = accumulate(starts.begin(), starts.end(), 0);

    // cout << "sum : " << sum << endl;

    ld res = sum;
    for(ld i = 1; i + 1 < n; i++) {
        ld t = h[i];
        for(int j = 0; j < n; j++) {
            for(int k = i + 1; k < n; k++) {
                // ld avg = (h[i-1] + h[i+1]) / 2 - eps;
                ld avg = h[j] + (h[k] - h[j]) * (i - j) / (k - j);
                // cout << "i : " << i << " h[i] : " << h[i] << endl;
                // cout << "h : " << h << endl;
                if(avg > t) {
                    // ld prev = get_left(i) + get_right(i);
                    h[i] = avg;
                    ld test = 0;
                    // cout << "h : " << h << endl;
                    for(int j = 0; j < n; j++) test += get_left(j);
                    // // cout << "change to average : " << avg << endl;
                    // // cout << "left : " << get_left(i) << " right : " << get_right(i) << endl;
                    // ld next = get_left(i) + get_right(i);
        
                    h[i] = t;
                    // ld test = sum + next - prev;
                    // if(i == 4) {
                        //     for(int j = 0; j < n; j++) cout << "j : " << j << " left[j] : " << get_left(j) << endl;
                        // }
                    // cout << "i : " << i << " prev : " << prev << " next : " << next << " test : " << test << endl;
                    // cout << "test : " << test << endl;
                    res = max(res, test);
                }
            }
        }
    }

    for(ld i = 0; i < n; i++) {
        get_left(i, 1);
        get_right(i, 1);
    }

    // cout << "wl : " << workleft << endl;
    // cout << "wr : " << workright << endl;

    for(ld i = 0; i < n; i++) {
        ld test = 0;
        if(i) test += workleft[i-1];
        if(i + 1 < n) test += workright[i+1];
        test += n - 1;
        res = max(res, test);
    }

    cout << res << '\n';

}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    ld casi; cin >> casi;
    for(ld i = 0; i < casi; i++) {

        solve();
    }

    return 0;
}