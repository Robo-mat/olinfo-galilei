/*
Segment tree con lazy propagation: supporta range update e query

Difficoltà: ***
Importanza: ***

teoria:
 - pdf di Carlin, pag. 24
 - https://training.olinfo.it/cph.pdf#page=268

problemi:
 - https://cses.fi/problemset/task/1735
 - https://training.olinfo.it/task/segtree
*/

#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using vl = vector<ll>;
using vi = vector<int>;

const ll IDENTITY = 0;

struct lsegment {
    int N, N2;
    vl T, L;

    lsegment() {}
    lsegment(int n, const vl &V) {
        init(n, V);
    }

    void init(int n, const vl &V){
        N = n;
        for(N2=1; N2<N; N2*=2);

        T.assign(2*N2, IDENTITY);
        L.assign(2*N2, IDENTITY);
        
        for(int i=0; i<N; i++)
            T[i+N2] = V[i];
        
        for(int i=N2-1; i>0; i--)
            T[i] = T[2*i] + T[2*i +1];
    }

    void propagate(int i, int tl, int tr){
        if(L[i] == 0) return;

        T[i] += (tr-tl+1) * L[i];
        
        if(tl!=tr){
            L[2*i] += L[i];
            L[2*i+1] += L[i];
        }
        
        L[i] = 0;
    }

    void upd(int i, int tl, int tr, int l, int r, ll x){ // [l, r]
        propagate(i, tl, tr);
        
        if(l>tr || r<tl) return;
        if(l<=tl && tr<=r){
            L[i] += x;
            propagate(i, tl, tr);
            return;
        }

        int tm = (tl+tr)/2;
        upd(2*i, tl, tm, l, r, x);
        upd(2*i+1, tm+1, tr, l, r, x);

        T[i] = T[2*i] + T[2*i+1];
    }

    void upd(int l, int r, ll x){ // [l, r)
        upd(1, 0, N2-1, l, r-1, x);
    }

    void upd(int p, ll x){
        upd(1, 0, N2-1, p, p, x);
    }

    ll query(int i, int tl, int tr, int l, int r){ // [l, r]
        propagate(i, tl, tr);

        if(l>tr || r<tl) return IDENTITY;
        if(l<=tl && tr<=r) return T[i];

        int tm = (tl+tr)/2;
        return query(2*i, tl, tm, l, r) + query(2*i+1, tm+1, tr, l, r);
    }

    ll query(int l, int r){ // [l, r)
        return query(1, 0, N2-1, l, r-1);
    }

    ll query(int p){
        return query(1, 0, N2-1, p, p);
    }

    void push(int i, int tl, int tr){
        propagate(i, tl, tr);
        if(tl!=tr){
            int tm = (tl+tr)/2;
            push(2*i, tl, tm);
            push(2*i+1, tm+1, tr);
        }
    }

    void push(){
        push(1, 0, N2-1);
    }
};

int main() {

    int N = 5;
    vl v = {3,1,8,10,5};
    lsegment S(N, v);

    assert(S.query(2) == 8);
    assert(S.query(2, 5) == 8+10+5);

    S.upd(0, 3, 1);
    assert(S.query(0) == 4);

    assert(S.query(1, 4) == 2+9+10);

    S.push();
    
    for(int i=0; i<N; i++)
        cout<<S.T[i+S.N2]<<" ";
    cout<<"\n";
}