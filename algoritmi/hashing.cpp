/*
Hashing di una stringa e pattern matching
Per una versione leggermante più semplice e versatile vedere hashing2.cpp

Difficoltà: ***
Importanza: ***

teoria:
 - pdf di Carlin, pag. 9
 - https://training.olinfo.it/cph.pdf#page=255

problemi:
 - https://training.olinfo.it/task/ois_periodicwords
 - https://training.olinfo.it/task/ois_casino
 - https://training.olinfo.it/task/ois_carry
*/

#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using vl = vector<ll>;

// spesso servono almeno due coppie diverse (M, P)

constexpr ll M = 1e9+7;
constexpr ll P = 31;

template<ll M, ll P> // è molto più veloce così (+constexpr per M e P)
struct strhash {
    int N;
    vl ppow, hash;

    strhash(const string &s): N(s.size()) {
        ppow.resize(N+1);
        hash.resize(N+1);

        hash[0] = 0;
        ppow[0] = 1;

        for(int i=1; i<=N; i++) {
            ppow[i] = (P * ppow[i-1]) % M;
            hash[i] = hash[i-1] + ((s[i-1] - 'a' + 1) * ppow[i-1] % M) % M;
        }
    }

    ll gethash(int l, int len){ // [l, l+len)
        return (hash[l+len] - hash[l] + M) % M;
    }

    bool cmphash(int i1, int i2, int len){
        ll h1 = gethash(i1, len) * ppow[i2] % M;
        ll h2 = gethash(i2, len) * ppow[i1] % M;
        return h1==h2;
    }
};

ll hash_once(const string &s) {
    ll h = 0;
    ll pp = 1;
    for(char c:s) {
        h = (h + pp * (c - 'a' + 1)) % M;
        pp = (pp * P) % M;
    }
    return h;
}

int find(const string &s, const string &p) {
    string comb = p + "#" + s;
    strhash<M, P> H(comb);

    int count = 0;
    int maxn = comb.size()-p.size()+1;
    for(int i=p.size()+1; i < maxn; i++)
        count += H.cmphash(0, i, p.size());

    return count-1;
}

int main(){

    string s = "abacabab";
    string p = "ab";

    int count = find(s, p);

    assert(count == 3);
}