#include <bits/stdc++.h>

using namespace std;
using ll = long long;

using vl = vector<ll>;

struct node;
using pnode = node*;

void split(pnode t, ll key, pnode &l, pnode &r);
pnode merge(pnode l, pnode r);

void insert(pnode &t, ll key);
pnode erase(pnode &t, ll key);

pnode build(const vl &v);
pnode search(pnode t, ll key);

int index_of_key(pnode t, ll key);
pnode node_by_index(pnode t, int idx);

int size(pnode t);
void upd(pnode t);
void join(pnode t, pnode l, pnode r);

const int MAXN = 1e6;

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

pnode nd[MAXN];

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

void insert(pnode &t, ll key) {
    if(search(t, key)) return;
    
    pnode n = new node(key);
    pnode l, r;

    split(t, key, l, r);
    t = merge(merge(l, n), r);
}

void delete_tree(pnode t) {
    if(!t) return;
    delete_tree(t->l);
    delete_tree(t->r);
    delete t;
}

pnode erase(pnode &t, ll key) {
    pnode l, r, el;
    split(t, key, l, el);
    split(el, key+1, el, r);
    t = merge(l, r);

    return el;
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

pnode search(pnode t, ll key) {
    while(t && t->key != key)
        t = (t->key > key)? t->l : t->r;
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