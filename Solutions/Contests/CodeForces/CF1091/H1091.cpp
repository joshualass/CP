#include <bits/stdc++.h>
typedef long long ll;
typedef long double ld;
using namespace std;
#define sz(x) (int) (x).size()

// #pragma GCC optimize("Ofast,fast-math,unroll-loops,no-stack-protector") 
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,avx,mmx,avx2,fma,tune=native") 

const int N = 2e5 + 1;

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
    sort(prime.begin(), prime.end());
}

bitset<N> moves, cand, nx;
int g[N];

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    sieve();
    int n, f; cin >> n >> f;

    for(int i = 0; i < sz(prime) && prime[i] < N; i++) {
        int x = prime[i];
        moves[x] = 1;
        for(int j = 0; j < sz(prime) && x * prime[j] < N && j <= i; j++) {
            int y = prime[j];
            // cout << "x : " << x << " y : " << y << " x * y : " << x * y << endl;
            moves[x * y] = 1;
        }
    }

    // for(int i = 0; i < N; i++) cout << "i : " << i << " m[i] : " << moves[i] << endl;

    moves[f] = 0;
    cand.set();

    for(int i = 0; i < N; i++) {
        int first = cand._Find_first();
        if(first == N) break;
        nx = cand;
        // cout << "i : " << i << endl;
        while(1) {
            // cout << "first : " << first << endl;
            g[first] = i;
            nx[first] = 0;
            cand[first] = 0;
            nx &= ~(moves << first);
            first = nx._Find_first();
            if(first == N) break;
        }
    }

    // for(int i = 0; i < N; i++) cout << "i : " << i << " g[i] : " << g[i] << endl;

    int grundy = 0;

    for(int i = 0; i < n; i++) {
        int b, w, r; cin >> b >> w >> r;
        grundy ^= g[w - b - 1];
        grundy ^= g[r - w - 1];
    }

    // cout << "g : " << grundy << endl;

    if(grundy) {
        cout << "Alice\nBob\n";
    } else {
        cout << "Bob\nAlice\n";
    }

    return 0;
}
