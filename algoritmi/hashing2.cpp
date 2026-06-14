/*
Versione più comoda e versatile di hashing.cpp

Difficoltà: ***
Importanza: ***

H(s) = sum( s[i] * p ^ (len(s) - i - 1) )
H[l..r) = H[0..r) - H[0..l) * p ^ (r-l)

teoria ed esercizi: vedi hashing.cpp
*/

#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using vl = vector<ll>;

// spesso servono almeno due coppie diverse (M, P)

constexpr ll M = 1e9+7;
constexpr ll P = 31;

template <ll M, ll P> // è molto più veloce così (+constexpr per M e P)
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
            hash[i] = (P*hash[i-1] + (s[i-1] - 'a' + 1)) % M;
        }
    }

    ll gethash(int i, int len){ // [l, l+len)
        return (hash[i+len] - (ppow[len]*hash[i] % M) + M) % M;
    }

    bool cmphash(int i1, int i2, int len){
        return gethash(i1, len) == gethash(i2, len);
    }
};

ll hash_once(const string &s) {
    ll h = 0;
    for(char c:s)
        h = (P*h + (c-'a'+1))%M;
    return h;
}

int find(const string &s, const string &p){
    strhash<M, P> H(s);

    ll phash = hash_once(p);

    int count = 0;
    int maxi = s.size()-p.size();

    for(int i=0; i <= maxi; i++)
        count += (phash == H.gethash(i, p.size()));

    return count;
}

int main(){

    string s = "abacabab";
    string p = "ab";

    int count = find(s, p);

    assert(count == 3);
}