/*
Segment tree, versione ricorsiva. Risponde a query su sottoarray (somma) con point update (assegnazione)

Difficoltà: ***
Importanza: ****

Teoria:
 - pdf di Carlin, pag. 19
 - https://training.olinfo.it/cph.pdf#page=99

Problemi:
 - https://cses.fi/problemset/task/1649
 - https://cses.fi/problemset/task/1651
 - https://training.olinfo.it/task/ois_renovations
 - https://cses.fi/problemset/task/3226
*/

#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using vi = vector<int>;
using vl = vector<ll>;

const ll IDENTITY = 0;

struct segment {
    int N;
    vl T;

    segment() {}
    segment(int n, const vl &V){
        init(n, V);
    }

    void init(int n, const vl &V) {
        for(N=1; N<n; N*=2);

        T.assign(2*N, IDENTITY);
        
        for(int i=0; i<n; i++)
            T[i+N] = V[i];

        for(int i=N-1; i>0; i--)
            T[i] = T[2*i] + T[2*i+1];
    }

    void upd(int p, ll x){
        p += N;
        T[p] = x;
        while(p>1){
            p/=2;
            T[p] = T[2*p] + T[2*p+1];
        }
    }

    ll query(int i, int tl, int tr, int l, int r){ // [l,r]
        if(l>tr || r<tl) return IDENTITY;
        if(l<=tl && tr<=r) return T[i];

        int tm = (tl+tr)/2;
        return query(2*i, tl, tm, l, r) + query(2*i+1, tm+1, tr, l, r);
    }

    ll query(int l, int r){ //[l, r)
        return query(1, 0, N-1, l, r-1);
    }

    ll query(int p){
        return T[p+N];
    }
};

int main(){
    int N = 5;
    vl V = {1,2,3,4,5};

    segment S(N, V);

    assert(S.query(1, 5) == 2+3+4+5);

    S.upd(2, 4);
    assert(S.query(2) == 4 && S.query(0, 3) == 1+2+4);
}