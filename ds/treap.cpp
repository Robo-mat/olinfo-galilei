/*
Treap: albero binario di ricerca bilanciato randomizzato
In questa versione funge da set ordinato
con possibilità di fare query su range o di ricavare un elemento dall'indice

Difficoltà: ****
Importanza: ***

teoria:
 - https://cp-algorithms.com/data_structures/treap.html
 - https://wiki.olinfo.it/2024/treaps.pdf

problemi:
 - non ne conosco con questa versione (sono tutti col treap implicito)
*/

#include <bits/stdc++.h>

using namespace std;

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using ll = long long;

using vl = vector<ll>;

struct node;
using pnode = node*;

const int MAXN = 1e6;

constexpr ll MOD = 1e9+7;

ll seed = 34665427;

ll myrand() {
    constexpr ll a = 34242323;
    constexpr ll b = 10211930;
    return seed = (seed * a + b) % MOD;;
}

struct node {
    pnode l=nullptr, r=nullptr;

    ll key;
    int pr, size;

    void init(ll k) {
        key = k;
        pr = myrand();
        size = 1;
    }
};

node nd[MAXN]; // preallocazione

int size(pnode t) {
    return t? t->size : 0;
}

pnode upd(pnode t) {
    if(!t) return t;
    t->size = size(t->l) + size(t->r) + 1;
    return t;
}

void split(pnode t, pnode &l, pnode &r, ll key) {
    if(!t) {
        l = r = nullptr;
        return;
    }

    if(t->key < key) {
        split(t->r, t->r, r, key);
        l = t;

    } else { // valori con nd.key == key vanno a dx
        split(t->l, l, t->l, key);
        r = t;
    }

    upd(t);
}

pnode merge(pnode l, pnode r) {
    if(!l) return r;
    if(!r) return l;

    pnode t;

    if(l->pr > r->pr) {
        t = l;
        t->r = merge(t->r, r);
    } else {
        t = r;
        t->l = merge(l, t->l);
    }

    return upd(t);
}

pnode merge_generic(pnode a, pnode b) {
    if(!a) return b;
    if(!b) return a;
    
    if(a->pr < b->pr) swap(a, b); // a ha priority maggiore
    
    pnode bl, br;
    split(b, bl, br, a->key);

    a->l = merge_generic(a->l, bl);
    a->r = merge_generic(a->r, br);

    return a;
}

pnode search(pnode t, ll key) {
    while(t && t->key != key)
        t = (t->key > key)? t->l : t->r;
    return t;
}

void insert(pnode &t, pnode n) {
    if(search(t, n->key)) return;
    pnode l, r;
    split(t, l, r, n->key);
    t = merge(merge(l, n), r);
}


pnode erase(pnode &t, ll l, ll r) { // erase [l, r)
    pnode tl, tr, er;
    split(t, er, tr, r);
    split(er, tl, er, l);
    t = merge(tl, tr);
    return er;
}

pnode erase(pnode &t, ll key) {
    return erase(t, key, key+1);
}

int index_of_key(pnode t, ll key) {
    int idx = 0;
    while(t && t->key != key){
        if(t->key > key)
            t = t->l;
        else {
            idx += size(t->l)+1;
            t = t->r;
        }
    }
    return t? idx+size(t->l) : -1;
}

pnode node_by_index(pnode t, int idx) {
    int cur = 0;
    while(t && cur+size(t->l) != idx){
        if(cur+size(t->l) > idx) {
            t = t->l;
        } else {
            cur += size(t->l)+1;
            t = t->r;
        }
    }
    return t;
}

pnode build(int N, vl &v) {
    pnode t = nullptr;
    
    forall(i, 0, N) {
        nd[i].init(v[i]);
        insert(t, &nd[i]);
    }
    
    return t;
}

void dfs(pnode t, int d) {
    if(!t) return;

    dfs(t->r, d+1);
    cout<<string(2*d, ' ')<<setw(3)<<t->key<<": "<<t->size<<"\n"; //<<", "<<t->pr<<"\n";

    dfs(t->l, d+1);
}

void dfs(pnode t) {
    dfs(t, 0);
    cout<<"\n\n";
}

int main() {

    //seed = time(0); // per vero random

    int N = 8;
    vl v = {0, 2, 3, -1, 4, 7, 9, -10};

    pnode t = build(N, v);

    nd[N].init(-1);
    insert(t, &nd[N]);
    
    assert(search(t, -1));
    assert(!search(t, -2));

    pnode l, r;
    split(t, l, r, -1);

    dfs(l);
    dfs(r);

    t = merge(l, r);

    erase(t, -1);
    assert(!search(t, -1));

    dfs(t);

    assert(node_by_index(t, 5)->key == 7);
    assert(index_of_key(t, 7) == 5);
}