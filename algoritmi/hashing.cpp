#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using vl = vector<ll>;

const ll M = 1e9+7;
const ll P = 31;

struct strhash {
    ll m, p;
    int n;
    vl ppow, hash;

    strhash(ll m, ll p, const string &s): m(m), p(p), n(s.size()) {

        ppow.resize(n+1);
        ppow[0] = 1;
        for(int i=1; i<=n; i++)
            ppow[i] = (p * ppow[i-1]) % m;
        
        hash.resize(n+1);
        hash[0] = 0;
        for(int i=1; i<=n; i++)
            hash[i] = hash[i-1] + ((s[i-1] - 'a' + 1) * ppow[i-1] % m) % m;
    }

    ll substr(int l, int r){ // [l, r)
        return (hash[r] - hash[l] + m) % m;
    }

    bool cmphash(int l1, int r1, int l2, int r2){
        ll h1 = substr(l1, r1) * ppow[l2+1] % m;
        ll h2 = substr(l2, r2) * ppow[l1+1] % m;
        return h1==h2;
    }
};

int find(const string &s, const string &p){
    string comb = p + "#" + s;
    strhash H(M, P, comb);

    int count = 0;
    for(int i=0; i <= comb.size()-p.size(); i++)
        count += H.cmphash(i, i+p.size(), 0, p.size());

    return count-1;
}

int main(){

    string s = "abacabab";
    string p = "ab";

    int count = find(s, p);

    assert(count == 3);
}