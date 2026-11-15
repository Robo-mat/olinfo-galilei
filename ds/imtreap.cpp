/*
Treap: albero binario di ricerca bilanciato randomizzato
In questa versione (detta implicita) tiene un array e supporta query su range e
modifiche agli elementi e/o alle posizioni (es.reverse, cut and paste,...)

Difficoltà: ****
Importanza: ***

Teoria:
 - https://cp-algorithms.com/data_structures/treap.html
 - https://wiki.olinfo.it/2024/treaps.pdf

Problemi:
 - https://training.olinfo.it/task/vasi2
 - https://cses.fi/problemset/task/2074
 - https://cses.fi/problemset/task/2072/
 - https://qoj.ac/problem/12237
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

ll seed = 141241;

ll myrand() {
    constexpr ll a = 3113424;
    constexpr ll b = 11143234;
    return seed = (seed*a + b) % MOD;
}


struct node {
    pnode l=nullptr, r=nullptr;

    ll val, sum; // esempio di informazioni che si possono tenere;
    int pr, size;

    bool rev;

    void init(ll x) {
        val = x;
        sum = x;
        pr = myrand();
        size = 1;
        rev = 0;
    }

    void init(ll x, int p) {
        init(x);
        pr = p;
    }
};

node nd[MAXN]; // preallocazione

ll getval(pnode t) {
    return t? t->val : 0;
}

ll getsum(pnode t) {
    return t? t->sum : 0;
}

int getsize(pnode t) {
    return t? t->size : 0;
}

pnode upd(pnode t) {
    if(!t) return t;
    t->sum = getsum(t->l) + getsum(t->r) + getval(t);
    t->size = getsize(t->l) + getsize(t->r) + 1;
    return t;
}

pnode push(pnode t) {
    if(!t) return t;
    if(t->l) t->l->rev ^= t->rev;
    if(t->r) t->r->rev ^= t->rev;
    if(t->rev) swap(t->l, t->r);
    t->rev = 0;
    return t;
}

void split(pnode t, pnode &l, pnode &r, int x) { // x elementi nell'albero sinistro
    if(!t) {
        l = r = nullptr;
        return;
    }

    push(t);

    if(getsize(t->l) < x) {
        split(t->r, t->r, r, x-getsize(t->l)-1);
        l = t;
    } else {
        split(t->l, l, t->l, x);
        r = t;
    }

    upd(t);
}

pnode merge(pnode l, pnode r) { // uguale al treap normale
    if(!l) return r;
    if(!r) return l;

    push(l);
    push(r);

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


pnode search(pnode t, int i) {
    while(t) {
        push(t);

        int j = getsize(t->l);

        if(j == i) return t;
        if(j < i) {
            t = t->r;
            i -= j+1;
        } else t = t->l;
    }

    return nullptr;
}


pnode build(int N, vl &v) {
    pnode t = nullptr;

    forall(i, 0, N) {
        nd[i].init(v[i]);
        t = merge(t, &nd[i]);
    }

    return t;
}

void dfs(pnode t, int d=0) {
    if(!t) return;
    
    push(t);

    dfs(t->r, d+1);
    
    cout<<string(2*d, ' ')<<format("[v: {} s: {}]\n", getval(t), getsum(t)); //<<", "<<t->pr<<"\n";

    dfs(t->l, d+1);
}

ll getsum(pnode &t, int l, int r) {
    pnode tl, tm, tr;
    split(t, tm, tr, r);
    split(tm, tl, tm, l);
    
    // tm rappresenta l'intervallo [l, r), ci si possono fare query varie

    ll res = getsum(tm);

    t = merge(tl, merge(tm, tr));
    return res;
}

void reverse(pnode &t, int l, int r) {
    pnode tl, tm, tr;
    split(t, tm, tr, r);
    split(tm, tl, tm, l);

    tm->rev = 1;
    
    t = merge(tl, merge(tm, tr));
}

void rotate(pnode &t, int x) { // rotazione a sinistra di x
    int s = getsize(t);
    
    x = ((x%s)+s)%s;
    
    pnode tl, tr;
    split(t, tl, tr, x);
    t = merge(tr, tl);
}

int main() {

    //seed = time(0); // per vero random

    int N = 8;
    vl v = {0, 2, 3, -1, 4, 7, 9, -10};

    pnode t = build(N, v);

    assert(getsum(t, 2, 5) == 6);
    assert(getsum(t, 5, 6) == search(t, 5)->val);

    rotate(t, 5);

    assert(search(t, 0)->val == 7);

    dfs(t);

    reverse(t, 0, 2);

    dfs(t);

    assert(getsize(t) == N);
}