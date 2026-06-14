/*
Segment tree sparso: opera su un range di valori molto ampio e crea i nodi solo quando servono.
Solitamente può essere sostituito dall'index compression ma non quando le query sono online

Difficoltà: ***
Importanza: ***

teoria:
 - pdf di Carlin, pag. 29
 - https://cp-algorithms.com/data_structures/segment_tree.html#dynamic-segment-tree

problemi:
 - https://cses.fi/problemset/task/1144 (si può fare anche con index compression)
*/

#include <bits/stdc++.h>

using namespace std;

using ll = long long;

const ll IDENTITY = 0;

struct node {
    int l=-1, r=-1;
    ll val = IDENTITY;

    node() {}
    node(int l, int r, ll val): l(l), r(r), val(val) {}

    void upd(const vector<node> &T){
        val = T[l].val + T[r].val;
    }
};

struct ssegment {
    ll N, N2;
    vector<node> T;

    ssegment() {}
    ssegment(ll n){
        init(n);
    }
    
    void init(ll n){
        N = n;
        for(N2 = 1; N2<N; N2*=2);

        T.emplace_back();
    }

    void extend(int i){
        if(T[i].l == -1){
            T[i].l = T.size();
            T.emplace_back();
        }
        
        if(T[i].r == -1){
            T[i].r = T.size();
            T.emplace_back();
        }
    }

    void upd(int i, ll tl, ll tr, ll p, ll x){
        if(tl == tr){
            T[i].val = x;
            return;
        }

        extend(i);

        ll tm = (tl + tr)/2;
        if(p <= tm)
            upd(T[i].l, tl, tm, p, x);
        else
            upd(T[i].r, tm+1, tr, p, x);
        
        T[i].upd(T);
    }

    void upd(ll p, ll val){
        upd(0, 0, N2-1, p, val);
    }

    ll query(int i, ll tl, ll tr, ll l, ll r){ // [l, r]
        if(l>tr || r<tl) return IDENTITY;
        if(l<=tl && tr<=r) return T[i].val;
        
        extend(i);
        
        ll tm = (tl+tr)/2;
        return query(T[i].l, tl, tm, l, r) + query(T[i].r, tm+1, tr, l, r);
    }

    ll query(ll l, ll r){ // [l, r)
        return query(0, 0, N2-1, l, r-1);
    }
};

int main(){
    ll N = 1e12;
    ssegment S(N);

    S.upd(1e9+7, 45);
    S.upd(1e9+6, 42);
    S.upd(10, 1);

    assert(S.query(11, 1e12) == 42+45);
    assert(S.query(0, 10) == 0);
    assert(S.query(10, 1e9+7) == 1+42);
}