/*
LCA (Lowes Common Cncestor): dati due nodi a,b di un albero,
trova il nodo con profondità massima che è antenato sia di a che di b

teoria:
 - https://training.olinfo.it/cph.pdf#page=177

problemi:
 - https://cses.fi/problemset/task/1688
 - https://training.olinfo.it/task/lca
 - https://training.olinfo.it/task/weoi_multihop
 - https://training.olinfo.it/task/itacpc_bookcase (serve anche string hashing)
*/

#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using vi = vector<int>;
using aii = array<int, 2>;

vector<vi> G;
int N;

int log2(int n) {
    return 31 - __builtin_clz(n);
}

struct lca {
    int N, L2;
    vector<vi> ST; // sparse table
    vector<aii> T; // T[i] = {tin[i], tout[i]}

    lca() {}
    lca(int n, const vi &P, const vi &E) { // P: parent array, E: euler tour
        init(n, P, E);
    }

    void init(int n, const vi &P, const vi &E) {
        N = n;
        
        for(L2 = 1; (1<<L2) < N; L2++);

        // sparse table
        ST.assign(N, vi(L2+1));
        forall(i, 0, N)
            ST[i][0] = P[i];
        
        forall(p, 0, L2) {
            forall(i, 0, N) {
                ST[i][p+1] = ST[ST[i][p]][p];
            }
        }

        // tin/tout
        T.assign(N, {-1, -1});
        forall(i, 0, 2*N) {
            int v = E[i];
            if(T[v][0] == -1) T[v][0] = i;
            else T[v][1] = i;
        }
    }

    bool anc(int a, int b) { // return (a is ancestor of b)
        return T[a][0] <= T[b][0] && T[b][1] <= T[a][1];
    }

    int query(int a, int b) {

        if(anc(a, b)) return a;
        if(anc(b, a)) return b;

        int k = L2;
        while(!anc(ST[a][0], b)) {
            for(; anc(ST[a][k], b); k--);
            a = ST[a][k];
        }
        
        return ST[a][0];
    }
};

void dfsP(vi &P, int v, int p) {
    P[v] = p;
    
    for(int c:G[v]){
        if(c==p) continue;
        dfsP(P, c, v);
    }
}

void dfsE(vi &E, int v, int p) {
    E.push_back(v);
    
    for(int c:G[v]){
        if(c==p) continue;
        dfsE(E, c, v);
    }

    E.push_back(v);
}

int main() {

    N = 8;
    G = {
        {1, 2},
        {0, 3, 4},
        {0,},
        {1, 5, 6},
        {7,},
        {},
        {},
        {},
    };

    vi P(N), E;
    dfsP(P, 0, 0);
    dfsE(E, 0, 0);

    lca LCA(N, P, E);

    assert(LCA.anc(1, 6));
    assert(LCA.query(4, 5) == 1);

    assert(LCA.query(2, 4) == 0);
    assert(LCA.query(1, 7) == 1);
}
