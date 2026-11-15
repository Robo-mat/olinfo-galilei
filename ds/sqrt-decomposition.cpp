/*
Sqrt decomposition: stesse funzionalità di un segment tree ma un po' più semplice.
Può essere utile in alcuni casi perché ha point update in O(1)
ma range update - non implementato qui - e query hanno complessità O(√N)

Difficoltà: **
Importanza: ***

Teoria:
 - https://training.olinfo.it/cph.pdf#page=261
 - https://cp-algorithms.com/data_structures/sqrt_decomposition.html

Problemi:
 - vedi segment/classic.cpp (non tutti i problemi saranno risolvibili - O(√N) è spesso troppo lento)
*/

#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using ll = long long;
using vl = vector<ll>;

struct sqrtdec {
    int N;
    vl up, down;

    const int K = 650;

    sqrtdec() {}
    sqrtdec(int n, const vl &v) {
        init(n, v);
    }

    void init(int n, const vl &v)  {
        N = n;
        
        down.resize(N);
        copy(v.begin(), v.end(), down.begin());

        up.resize(N/K + 1);

        forall(i, 0, N) {
            up[i/K] += down[i];
        }
    }

    void upd(int i, ll x) {
        ll d = x-down[i];
        down[i] = x;
        up[i/K] += d;
    }

    ll query(int l, int r) {

        ll res = 0;

        while(l<r) {
            if(l%K == 0 && l+K<=r) {
                res += up[l/K];
                l += K;

            } else {
                res += down[l];
                l++;
            }
        }

        return res;
    }

    ll query(int i) {
        return down[i];
    }
};


int main() {

    int N = 8;
    vl v = {1,2,3,4,5,6,7,8};

    sqrtdec S(N, v);

    assert(S.query(0, 3) == 6);

    S.upd(3, -6);

    assert(S.query(3, 5) == -1);
}