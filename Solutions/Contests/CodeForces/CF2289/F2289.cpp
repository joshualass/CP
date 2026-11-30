#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()
const int N = 1e6 + 1;

template<typename T>
ostream& operator<<(ostream& os, const vector<T> v) {
    for(auto x : v) os << x << " ";
    return os;
}

int pc[N];
/*
*************************************
need to build sieve --> sieve() 
*************************************
*/

int prime_factor[N]; //stores a prime factor of the number. If it is prime, stores itself.
vector <int> prime;

void sieve (int n = N) {
	std::fill (prime_factor, prime_factor + n, -1);
	for (int i = 2; i < n; ++i) {
		if (prime_factor[i] == -1) {
		    prime.push_back(i);
            prime_factor[i] = i;
        }
		for (int j = 0; j < prime.size () && i * prime[j] < n; ++j) {
			prime_factor[i * prime[j]] = prime[j];
			if (i % prime[j] == 0) break;
		}
	}
}

void find_divs(int idx, int p, vector<pair<ll,int>> &facts, vector<int> &nums) {
    if(idx == facts.size()) {
        nums.push_back(p);
        return;
    }
    for(int j = 0; j < facts[idx].second + 1; j++) {
        find_divs(idx + 1, p, facts, nums);
        p *= facts[idx].first;
    }
}

void prime_factorize(ll num, vector<pair<ll,int>> &prime_factors) {
    for(int i = 0; i < prime.size() && 1LL * prime[i] * prime[i] <= num; i++) {
        if(num % prime[i] == 0) {
            prime_factors.push_back({prime[i],0});
            while(num % prime[i] == 0) {
                prime_factors.back().second++;
                num /= prime[i];
            }
        }
        while(num < N && num != 1) {
            int t = prime_factor[num];
            prime_factors.push_back({t, 0});
            while(num % t == 0) {
                prime_factors.back().second++;
                num /= t;
            }
        }
    }
    if(num != 1) {
        prime_factors.push_back({num,1});
    }
}

//O(sqrt(n)), approx. cuberoot(n) factors. 
void find_divisors(int num, vector<int> &nums) {
    vector<pair<ll,int>> prime_factors;
    prime_factorize(num, prime_factors);
    find_divs(0, 1, prime_factors, nums);
}

void solve() {
    
    int n; cin >> n;
    ll res = 0;
    // set<

    for(int x = 1; x <= n; x++) {
        vector<int> p;
        int t = x;
        while(t > 1) {
            int pf = prime_factor[t];
            int par = 0;
            while(t % pf == 0) {
                par ^= 1;
                t /= pf;
            }
            if(par) p.push_back(pf);
        }
        cout << "x : " << x << " par : " << p << endl;
        for(int bm = 0; bm < 1 << sz(p); bm++) {
            int ny = 1, nz = 1;
            for(int i = 0; i < sz(p); i++) {
                if((bm >> i) & 1) {
                    ny *= p[i];
                } else {
                    nz *= p[i];
                }
            }
            ll add = 1LL * pc[n / nz] * pc[n / nz];
            cout << "bm : " << bm << " add : " << add << endl;
            res += add;
        }
    }

    cout << res << '\n';

}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    auto issquare = [&](int x) -> bool {
        int y = sqrt(x);
        while(y * y < x) y++;
        while(y * y > x) y--;
        return y * y == x;
    };

    for(int i = 1; i < N; i++) {
        if(issquare(i)) pc[i]++;
        pc[i] += pc[i - 1];
    }

    sieve();

    int casi; cin >> casi;
    for(int i = 0; i < casi; i++) {

        solve();
    }

    return 0;
}