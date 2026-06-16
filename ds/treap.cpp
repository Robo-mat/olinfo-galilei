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
 - https://training.olinfo.it/task/vasi2
 - https://cses.fi/problemset/task/2074
 - https://cses.fi/problemset/task/2072/
 - https://qoj.ac/problem/12237
*/

#include <bits/stdc++.h>

using namespace std;

using ll = long long;

using vl = vector<ll>;

struct node;
using pnode = node*;

const int MAXN = 1e6;

pnode nd[MAXN];


ll myrand() {
    constexpr ll M = 1e9+7;
    constexpr ll a = 34242323;
    constexpr ll b = 10211930;
    static ll seed = 1223131;

    seed = (seed * a + b) % M;
    return seed;
}

struct node {
    ll key;
    int pr, size;
    pnode l=NULL, r=NULL;

    node(ll key): key(key), pr(myrand()), size(1) {}
    node(ll key, int pr): key(key), pr(pr), size(1) {}
};


int size(pnode t) {
    return t? t->size : 0;
}

void upd(pnode t) {
    if(!t) return;
    t->size = size(t->l) + size(t->r) + 1;
}

void join(pnode t, pnode l, pnode r) {
    if(!t) return;
    t->l = l, t->r = r;
    upd(t);
}

void split(pnode t, ll key, pnode &l, pnode &r) {
    if(!t) {
        l = r = NULL;
        return;
    }

    if(t->key < key) {
        split(t->r, key, t->r, r);
        l = t;

    } else { // valori con nd.key == key vanno a dx
        split(t->l, key, l, t->l);
        r = t;
    }

    upd(t);
}

pnode merge(pnode l, pnode r) {
    if(!l) return r;
    if(!r) return l;

    if(l->pr > r->pr) {
        l->r = merge(l->r, r);
        return l;
    } else {
        r->l = merge(l, r->l);
        return r;
    }
}

pnode merge_generic(pnode a, pnode b) {
    if(!a) return b;
    if(!b) return a;
    if(a->pr < b->pr) swap(a, b); // a ha priority maggiore
    pnode bl, br;
    split(b, a->key, bl, br);
    a->l = merge_generic(a->l, bl);
    a->r = merge_generic(a->r, br);
    return a;
}

pnode search(pnode t, ll key) {
    while(t && t->key != key)
        t = (t->key > key)? t->l : t->r;
    return t;
}

void insert(pnode &t, ll key) {
    if(search(t, key)) return;
    pnode l, r;
    split(t, key, l, r);
    t = merge(merge(l, new node(key)), r);
}

pnode erase(pnode &t, int l, int r) { // erase [l...r)
    pnode tl, tr, el;
    split(t, l, tl, el);
    split(el, r, el, tr);
    t = merge(tl, tr);
    return el;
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

pnode build(const vl &v) {
    pnode t = NULL;
    for(ll i: v)
        insert(t, i);
    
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
    vl v = {0, 2, 3, -1, 4, 7, 9, -10};

    pnode t = build(v);

    insert(t, -1);
    
    assert(search(t, -1));
    assert(!search(t, -2));

    pnode l, r;
    split(t, -1, l, r);

    dfs(l);
    dfs(r);

    t = merge(l, r);

    erase(t, -1);
    assert(!search(t, -1));

    dfs(t);

    assert(node_by_index(t, 5)->key == 7);
    assert(index_of_key(t, 7) == 5);
}