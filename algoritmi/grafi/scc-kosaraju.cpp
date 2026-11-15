/*
Strongly connected components (SCC), algoritmo di Kosaraju
Due nodi u,v in un grafo diretto sono nella stessa SCC sse esiste almeno un percorso da u a v e uno da v a u

Difficoltà: ***
Importanza: ***

teoria:
 - pdf di Carlin, pag. 36
 - https://training.olinfo.it/cph.pdf#page=167

problemi:
 - https://cses.fi/problemset/task/1686
 - https://cses.fi/problemset/task/1683
 - https://training.olinfo.it/task/ois_dogtrick2
*/

#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using vi = vector<int>;
using vb = vector<bool>;

int N;

vector<vi> G, Gt;
vector<set<int>> C;

pair<vi, int> SCC() {

    vi T;
    vb V(N);

    auto dfs1 = [&](auto dfs1, int i) -> void {
        if(V[i]) return;
        V[i] = 1;

        for(int c:G[i])
            dfs1(dfs1, c);
        
        T.push_back(i);
    };

    forall(i, 0, N)
        dfs1(dfs1, i);

    Gt.resize(N);
    forall(i, 0, N) {
        for(int c:G[i])
            Gt[c].push_back(i);
    }

    vi scc(N);
    int ncc = 0;

    V.assign(N, 0);

    auto dfs2 = [&](auto dfs2, int i) -> void {
        if(V[i]) return;
        V[i] = 1;

        scc[i] = ncc;

        for(int c:Gt[i])
            dfs2(dfs2, c);
    };

    int j;
    for(int i=N-1; i>=0; i--){
        j = T[i];
        if(V[j]) continue;
        dfs2(dfs2, j);
        ncc++;
    }

    return {scc, ncc};
}

void buildC(const vi &scc, int ncc) {

    C.resize(ncc);

    forall(i, 0, N) {
        for(int c:G[i]) {
            if(scc[i] != scc[c])
                C[scc[i]].insert(scc[c]);
        }
    }
}

int main() {

    N = 7;
    G = {
        {1},
        {2},
        {0,3,4},
        {0,4},
        {5},
        {4},
        {},
    };

    auto [scc, ncc] = SCC();

    assert(ncc == 3);
    assert(scc[0] == scc[2] && scc[1] == scc[2] && scc[2] == scc[3]);
    assert(scc[4] == scc[5] && scc[4] != scc[0]);
    assert(scc[6] != scc[4] && scc[6] != scc[0]);

    buildC(scc, ncc);
}