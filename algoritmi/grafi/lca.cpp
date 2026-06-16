/*
LCA (Lowest Common Cncestor): dati due nodi a,b di un albero,
trova il nodo con profondità massima che è antenato sia di a che di b

Difficoltà: ***
Importanza: ***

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

struct LCA {
    vector<vi> up;

    vi tin, tout;
    int t;

    int H;

    void init(int rt=0) {
        for(H=1; (1<<H)<N; H++);
        H++;

        up.assign(H, vi(N));
        
        tin.resize(N);
        tout.resize(N);
        t = 0;

        dfs(rt, rt);
    }

    void dfs(int v, int p) {
        up[0][v] = p;

        forall(h, 1, H)
            up[h][v] = up[h-1][up[h-1][v]];

        tin[v] = t++;

        for(int c:G[v]) {
            if(c == p) continue;
            dfs(c, v);
        }

        tout[v] = t;
    }

    bool anc(int a, int b) {
        return tin[a]<=tin[b] && tout[b]<=tout[a];
    }

    int query(int a, int b) {
        if(anc(a, b)) return a;
        if(anc(b, a)) return b;

        int h = H-1;
        while(!anc(up[0][a], b)) {
            for(; anc(up[h][a], b); h--);
            a = up[h][a];
        }

        return up[0][a];
    }
};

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

    LCA lca;

    lca.init();

    assert(lca.anc(1, 6));
    assert(lca.query(4, 5) == 1);

    assert(lca.query(2, 4) == 0);
    assert(lca.query(1, 7) == 1);
}
