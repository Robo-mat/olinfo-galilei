/*
Fenwick tree (o binary indexed tree o BIT): simile ad un segment, più limitato ma più semplice

Difficoltà: **
Importanza: **

Teoria:
 - https://training.olinfo.it/cph.pdf#page=96
 - https://cp-algorithms.com/data_structures/fenwick.html (va più in dettaglio)

Problemi:
 - vedi segment/classic.cpp
*/

#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;
using ll = long long;

using vl=vector<ll>;

struct fenwick {
    int N;
    vl T;

    fenwick(){}
    fenwick(int n) { init(n); }
    fenwick(int n, const vl &V){ init(n, V); }

    void init(int n) {
        N = n;
        T.resize(N+1);
    }

    void init(int n, const vl &V){
        init(n);
        
        forall(i, 0, N)
            T[i+1] = T[i]+V[i];
        
        for(int i=N; i>0; i--) {
            T[i] -= T[i - (i&(-i))];
        }
    }

    ll sum(int i){ // [0, i)
        ll s = 0;
        while(i>0){
            s += T[i];
            i -= i&(-i);
        }
        return s;
    }

    ll sum(int l, int r){ // [l, r)
        return sum(r) - sum(l);
    }

    void add(int i, ll x){
        i++;
        while(i <= N){
            T[i] += x;
            i += i&(-i);
        }
    }
};

int main(){

    int N = 5;
    vl v = {1,2,3,4,5};

    fenwick F(N, v);

    assert(F.sum(3) == 1+2+3);
    assert(F.sum(1, 4) == 2+3+4);

    F.add(4, 4);
    assert(F.sum(0, 5) == 1+2+3+4+9);
}