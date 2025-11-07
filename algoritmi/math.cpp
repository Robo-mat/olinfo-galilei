#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using ll = long long;
using vi = vector<int>;

int log2(int n){
    return 31 - __builtin_clz(n);
}

int log2(ll n){
    return 63 - __builtin_clzll(n);
}

int gcd(int a, int b){
    if(a<b) swap(a, b);
    if(b==0) return a;
    return gcd(b, a%b);
}

int modexp(int b, int e, int m){

    if(e == 0) return 1;

    int res = modexp(b, e/2, m);
    res = (res*res)%m;

    if(e%2) res = (res * (b%m)) % m;
    return res;
}

vi divisors(int n){
    if(n==1) return {1};
    vi D = {1, n};

    for(int i=2; i*i <= n; i++){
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

int modexp_bigexp(int b, int e, int m){
    return modexp(b, e % phi(m), m);
}

int inverse(int x, int m){
    return modexp(x, phi(m)-1, m);
}

int inverse_mprime(int x, int m){
    return modexp(x, m-2, m);
}

vi inverses(int N, const vi &v, int m){
    vi pref(N), suf(N);
    pref[0] = suf[N-1] = 1;

    forall(i, 0, N-1){
        pref[i+1] = (pref[i]*v[i])%m;
        suf[N-i-2] = (suf[N-i-1]*v[N-i-1])%m;
    }

    int prod = (pref.back()*v.back())%m;
    int inv_prod = inverse(prod, m); // o inverse_mprime

    vi inv(N);
    forall(i, 0, N)
        inv[i] = ((pref[i]*suf[i])%m * inv_prod)%m;

    return inv;
}

int main(){

    assert(gcd(24, 18) == 6);

    int n = 2*2*2*2 * 3*3 * 17*17;
    assert(phi(n) == 2*2*2 * 3*2 * 16*17);

    int p = 7;
    assert(phi(p) == p-1);

    vi v = { 2, 3, 4 };
    vi inv = inverses(3, v, p);
    assert((inv[0] == 4) && (inv[1] == 5) && (inv[2] == 2));
}