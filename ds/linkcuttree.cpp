/*
Link-Cut tree
Mantiene una foresta e supporta operazioni di aggiunta/rimozione di un arco
e query su path e subtree (non implementate qui)

Difficoltà: *****
Importanza: *

teoria:
 - https://codeforces.com/blog/entry/75885 (implementazione)
 - https://courses.csail.mit.edu/6.851/spring21/scribe/lec19.pdf

problemi:
 - https://training.olinfo.it/task/preoii_taxi

*/

#include <bits/stdc++.h>

using namespace std;

constexpr int MAXN = 1e5 + 100;

struct node;
using pnode = node*;

struct node {
    pnode ch[2];
    pnode p;
    int val;

    bool rev;

    void init(int x) {
        ch[0] = ch[1] = p = nullptr;
        val = x;
        rev = 0;
    }
};

node nd[MAXN];

pnode push(pnode x) {
    if(!x || !x->rev) return x;

    if(x->ch[0]) x->ch[0]->rev ^= 1;
    if(x->ch[1]) x->ch[1]->rev ^= 1;
    swap(x->ch[0], x->ch[1]);
    x->rev = 0;

    return x;
}

int dir(pnode x) {
    pnode &p = x->p;
    if(!p) return -1;
    return (p->ch[0] == x) ? 0 : (p->ch[1]==x)? 1 : -1;
}

void setc(pnode x, pnode y, int d) {
    if(y) y->p = x;
    if(x) x->ch[d] = y;
}

void rotate(pnode x) {
    pnode y = x->p;
    pnode z = y->p;

    push(z), push(y), push(x);

    int dx = dir(x), dy = dir(y);

    setc(y, x->ch[!dx], dx);
    setc(x, y, !dx);

    x->p = z;
    if(~dy) z->ch[dy] = x;
}

void splay(pnode x) {
    push(x);
    while(~dir(x)) {
        pnode y = x->p, z = y->p;
        push(z), push(y), push(x);

        int dx = dir(x), dy = dir(y);
        if(~dy) rotate(dx==dy? y : x);
        rotate(x);
    }
}

void access(pnode x) {
    pnode u=x, v=nullptr;
    for(; u; v = u, u = u->p) {
        splay(u);
        u->ch[1] = v;
    }
    splay(x);
}

void reroot(pnode x) {
    access(x);
    x->rev = 1;
    push(x);
}

void link(pnode u, pnode v) {
    reroot(u);
    access(v);
    u->p = v; // pp
}

void cut(pnode u, pnode v) {
    reroot(u);
    access(v);
    v->ch[0] = u->p = nullptr;
}

pnode find(pnode x) {
    access(x);
    while(x->ch[0]) x = x->ch[0];
    return x;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int N, Q;
    cin>>N>>Q;

    for(int i=0; i<N; i++) {
        nd[i].init(i);
    }

    for(int q=0; q<Q; q++) {
        string ty;
        int u, v;
        cin>>ty>>u>>v;

        if(ty == "add") {
            link(&nd[u], &nd[v]);
        } else if(ty == "rem") {
            cut(&nd[u], &nd[v]);
        } else {
            bool ret = find(&nd[u]) == find(&nd[v]);
            cout<<(ret? "YES":"NO")<<"\n";
        }
    }
}