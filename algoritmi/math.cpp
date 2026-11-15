/*
Matematica: divisori, numeri primi, inversi modulari, fattoriali, binomiali,...

Difficoltà: varia (da ** a ****)
Importanza: varia (da * a *****)

teoria:
 - https://training.olinfo.it/cph.pdf#page=207
 - https://training.olinfo.it/cph.pdf#page=217

problemi:
 - troppi per segnarli qui
*/

#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

#define sz(x) (int)(x).size()

using namespace std;

using ll = long long;
using vi = vector<int>;
using vl = vector<ll>;

constexpr ll MOD = 1e9 + 7;

/*
Funzioni varie: bit count e divisori

Difficoltà: **
Importanza: ***** (eccetto phi)
*/

#define ctz __builtin_ctzll
#define clz __builtin_clzll
#define popcnt __builtin_popcountll

int log2(ll n){
    return 63 - clz(n);
}

int ceildiv(int a, int b) { // ceil(a/b)
    return (a+b-1)/b;
}

int gcd(int a, int b){
    if(a<b) swap(a, b);
    if(b==0) return a;
    return gcd(b, a%b);
}


vl divisors(ll n){
    if(n==1) return {1};
    vl D = {1, n};

    for(ll i=2; i*i <= n; i++){
        if(n%i == 0){
            D.push_back(i);
            if(i*i!=n) D.push_back(n/i);
        }
    }
    return D;
}

int phi(int n){
    int res = n;
    for(int i=2; i*i <= n; i++){
        if(n%i == 0){
            res -= res/i;
            while(n%i == 0) n/=i;
        }
    }
    if(n>1) res -= res/n;
    return res;
}

vi all_phi(int n) {
    vi phi(n+1);
    
    for(int i=1; i<=n; i++) {
        phi[i] += i; // phi[i] = i - sum[j|i, j<i](phi[j])
        for(int j=2*i; j<=n; j+=i)
            phi[j] -= phi[i];
    }

    return phi;
}


/*
somma di floor(n/i) per i=1...n
è anche la somma di d(i) per i=1...n
dove d(i) è il numero di divisori di i

Difficoltà: **
Importanza: ***
*/

ll sumdiv(ll N) {
    ll s = 0, i;

    for(i=1; i*i<=N; i++)
        s += N/i;
    
    return 2*s - (i-1) * (i-1);
}


/**
Crivello di eratostene
Trova i primi in [1, n]

Difficoltà: **
Importanza: ****
**/

const int MAXN = 1e6 + 10;

bool isp[MAXN];

void sieve() {
    fill(begin(isp), end(isp), 1);
    isp[0] = isp[1] = 0;

    for(int i=2; i<MAXN; i++) {
        if(!isp[i]) continue;
        for(int j=2*i; j<MAXN; j+=i)
            isp[j] = 0;
    }
}

/**
Algebra modulare 1: esponenziazione ed inversi modulari

Difficoltà: ***
Importanza: ****
**/

ll modexp(ll b, ll e){ // modulo costante (più veloce)
    if(e == 0) return 1;
    ll res = modexp(b, e/2);
    res = (res*res) % MOD;
    if(e%2) res = (res * b) % MOD;
    return res;
}

ll modexp(ll b, ll e, ll m) { // modulo generico (più lento)
    if(e == 0) return 1;
    ll res = modexp(b, e/2, m);
    res = (res*res) % m;
    if(e%2) res = (res * b) % m;
    return res;
}

ll inverse(ll x) {
    return modexp(x, MOD-2);
}

vl inverses(int N, const vl &v){
    vl pref(N), suf(N);
    pref[0] = suf[N-1] = 1;

    forall(i, 1, N){
        pref[i] = (pref[i-1] * v[i-1]) % MOD;
        suf[N-1-i] = (suf[N-i] * v[N-i]) % MOD;
    }

    ll prod = (pref[N-1] * v[N-1]) % MOD;
    ll inv_prod = inverse(prod);

    vl inv(N);
    forall(i, 0, N)
        inv[i] = (((pref[i]*suf[i]) % MOD) * inv_prod) % MOD;

    return inv;
}

/*
Algebra modulare 2: fattoriali e binomiali

Difficoltà: ***
Importanza: ***
*/

vl fact, inv_fact;

void factorials(int N) { // calcola i fattoriali (e gli inversi) fino ad N: utili per i binomiali, catalan,...
    fact.resize(N+1);
    inv_fact.resize(N+1);

    fact[0] = 1;
    forall(i, 1, N+1)
        fact[i] = (fact[i-1] * i) % MOD;

    inv_fact[N] = modexp(fact[N], MOD-2);
    
    for(int i=N-1; i>=0; i--)
        inv_fact[i] = (inv_fact[i+1] * (i+1)) % MOD;
}


ll binomial(int n, int k) {
    if(k>n)return 0;
    return (((fact[n] * inv_fact[k]) % MOD) * inv_fact[n-k]) % MOD;
}

ll fast_inverse(int i) {
    return (inv_fact[i] * fact[i-1]) % MOD;
}

ll catalan(int n) { // catalan(n) = binomial(2n, n) / (n+1) = (2n)! / (n! (n+1)!)
    return (((fact[2*n] * inv_fact[n]) % MOD) * inv_fact[n+1]) % MOD;
}

/*
Test di primalità Miller-Rabin

Infallibile per valori < 2^32 (per valori più alti servono altre basi)

Difficoltà: ***
Importanza: *
*/

constexpr ll bases[] = {2, 7, 61};

bool isprime(ll n) { // n*n deve stare in un ll
    
    if(n == 2 || n == 3 || n == 5) return 1;
    if(n<=1 || n%2 == 0 || n%3 == 0 || n%5 == 0) return 0;

    ll h = n-1;
    
    int k = __builtin_ctzll(h);
    h >>= k;
    
    ll x;

    for(auto b:bases) {
        if(n == b) return 1;

        x = modexp(b, h, n);

        if(x == 1 || x == n-1) continue;

        for(int j=1; j<k; j++) {
            x = (x * x) % n;

            if(x == 1 || x == n-1) break;
        }

        if(x != n-1) return 0;
    }

    return 1;
}


/*
Interpolazione di Lagrange
Trova P(x) dato P(0), P(1),..., P(deg(P))

Difficoltà: ****
Importanza: *
*/

int linter(const vl &y, ll x) {
    if(x < sz(y)) return y[x];

    ll ans = 0;
    ll k = 1;

    forall(j, 1, sz(y)) {
        k = (k * (x - j + MOD)) % MOD;
        k = (k * inverse(MOD - j)) % MOD;
    }

    forall(i, 0, sz(y)) {
        ans = (ans + y[i]*k) % MOD;
        
        if(i+1 >= sz(y)) break;

        k = (k * (x-i) % MOD * inverse(x - (i + 1))) % MOD;
        k = (k * (i + MOD - (sz(y) - 1)) % MOD * inverse(i + 1)) % MOD;
    }

    return ans;
}

int main(){

    assert(gcd(24, 18) == 6);
    assert(gcd(8, 13) == 1);

    ll n = 24;
    vl div = divisors(n);
    for(ll d:div)
        assert(n%d == 0);
    

    n = 2*2*2*2 * 3*3 * 17*17;
    assert(phi(n) == 2*2*2 * 3*2 * 16*17);
    assert(phi(7) == 6);


    sieve();

    assert(isp[7]);
    assert(!isp[999999]);


    vl v = {2, 3, 4};
    vl inv = inverses(3, v);
    forall(i, 0, 3)
        assert((v[i] * inv[i])%MOD == 1);
    
    
    factorials(10);

    forall(i, 1, 11)
        assert((fact[i] * inv_fact[i])%MOD == 1);

    assert(binomial(9, 3) == 84);
    assert(binomial(10, 4) == binomial(10, 6));
    
    assert((9 * fast_inverse(9)) % MOD == 1);
    
    assert(catalan(4) == 14);


    assert(!isprime(1));
    assert(isprime(3));
    assert(isprime(101));
    assert(!isprime(1233131767));
    assert(isprime(1233131789));
}