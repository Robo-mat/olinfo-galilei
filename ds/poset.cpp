/*
Non so come chiamarla. La chiamo poset perché si può pensare
come il set dei minimali di un poset di coppie (x, y), dove
    (x1, y1) <= (x2, y2) <=> (x1 <= x2) && (y1 >= y2)

La DS supporta aggiunta di punti (x, y) e query di minima y di un punto con x >= k

Difficoltà: **
Importanza: ***
*/

#include <bits/stdc++.h>

using ll = long long;

#define fi first
#define se second

using namespace std;

const ll inf = 1e17;

struct poset {
    map<ll, ll> P;

    poset() {
        P[inf] = inf;
    }

    void add(ll x, ll y) {
        auto it = P.lower_bound(x);

        if(it->se <= y) return;

        for(; it!=P.begin(); it=P.erase(prev(it)))
            if(prev(it)->se < y) break;
        
        P[x] = y;
    }

    ll query(ll k) { // min y con x >= k  
        return P.lower_bound(k)->se;
    }
};