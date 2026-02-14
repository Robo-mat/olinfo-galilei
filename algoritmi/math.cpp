#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using ll = long long;
using vi = vector<int>;
using vl = vector<ll>;

constexpr ll MOD = 1e9 + 7;

/****** funzioni varie ******/

#define ctz __builtin_ctzll
#define clz __builtin_clzll
#define popcnt __builtin_popcountll

int log2(ll n){
    return 63 - clz(n);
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

/** algebra modulare 1: esponenziazione ed inversi modulari **/

ll modexp(ll b, ll e){
    if(e == 0) return 1;
    ll res = modexp(b, e/2);
    res = (res*res) % MOD;
    if(e%2) res = (res * b) % MOD;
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

/** algebra modulare 2: test di primalità **/


ll modexp(ll b, ll e, ll m) {
    if(e == 0) return 1;
    ll res = modexp(b, e/2, m);
    res = (res * res) % m;
    if(e%2) res = (res * b) % m;
    return res;
}

const ll bases[3] = {2, 7, 61};

bool isprime(ll n) { // valido per valori < 2^32
    
    if(n%2==0 || n%3==0 || n%5==0)
        return (n==2) || (n==3) || (n==5);

    ll h = n-1;
    
    int k = ctz(h);
    h >>= k;
    
    ll x;

    for(ll b:bases) {
        if(n == b) return 1;

        x = modexp(b, h, n);

        if((x == 1) || (x == n-1)) continue;

        for(int j=1; j<k; j++) {
            x = (x*x) % n;

            if((x == 1) || (x == n-1)) break;
        }

        if(x != n-1) return 0;
    }

    return 1;
}

/** algebra modulare 3: fattoriali e binomiali **/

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

    assert(isprime(1e9+7));
    assert(isprime(1e9+9));
    
    assert(!isprime(1231440234));
    
    assert(isprime(61));
    assert(!isprime(14));
}