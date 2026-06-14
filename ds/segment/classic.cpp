/*
Segment tree, versione ricorsiva. Risponde a query su sottoarray (somma) con point update (assegnazione)

Difficoltà: ***
Importanza: ****

teoria:
 - pdf di Carlin, pag. 19
 - https://training.olinfo.it/cph.pdf#page=99

problemi:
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
    int N, N2;
    vl T;

    segment() {}
    segment(int n, const vl &V){
        init(n, V);
    }

    void init(int n, const vl &V){
        N = n;
        for(N2=1; N2<N; N2*=2);

        T.assign(2*N2, IDENTITY);
        
        for(int i=0; i<N; i++)
            T[i+N2] = V[i];

        for(int i=N2-1; i>0; i--)
            T[i] = T[2*i] + T[2*i+1];
    }

    void upd(int p, ll x){
        p += N2;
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
        return query(1, 0, N2-1, l, r-1);
    }

    ll query(int p){
        return T[p+N2];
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