/*
2SAT con l'algoritmo classico (SCC)

Difficoltà: ***
Importanza: **

Teoria:
 - https://training.olinfo.it/cph.pdf#page=170
 - per SCC vedi il file apposito

Problemi:
 - https://cses.fi/problemset/task/3312
 - https://training.olinfo.it/task/ois_textpieces (probabilmente si può fare senza)
*/

#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using vi = vector<int>;
using vb = vector<bool>;


pair<vi, int> SCC(int N, const vector<vi> &G) {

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

    vector<vi> Gt(N);
    forall(i, 0, N) {
        for(int c:G[i])
            Gt[c].push_back(i);
    }

    vi scc(N);
    int ncc = 0;

    V.assign(N, 0);

    auto dfs2 = [&](auto dfs2, int i) -> bool {
        if(V[i]) return 0;
        V[i] = 1;

        scc[i] = ncc;

        for(int c:Gt[i])
            dfs2(dfs2, c);
        
        return 1;
    };

    for(int i=N-1; i>=0; i--) {
        if(dfs2(dfs2, T[i]))
            ncc++;
    }

    return {scc, ncc};
}

auto var = [](int idx, bool neg) { return 2*idx + !neg; };
using clause = array<int, 2>;

pair<bool, vb> solve_2SAT(int V, const vector<clause> &C) { // V = numero di variabili

    vector<vi> G(2*V);

    for(auto [v1, v2]:C) {
        G[v1^1].push_back(v2);
        G[v2^1].push_back(v1);
    }

    auto [scc, ncc] = SCC(2*V, G);

    vb ass(V);
    for(int i=0; i<2*V; i+=2) {
        if(scc[i] == scc[i+1])
            return {0, {}};
        
        ass[i/2] = scc[i] < scc[i+1]; // l'outout di scc (kosaraju) è in ordine topologico
    }

    return {1, ass};
}

bool verify_2SAT(vector<clause> &C, vb &ass) {

    auto agree = [&](int v) { return ass[v/2] == (v&1); };

    for(auto [v1, v2]:C) {
        if(!(agree(v1) || agree(v2)))
            return 0;
    }

    return 1;
}

int main() {

    bool ret;
    vb ass;


    // test 1 (SAT)

    int V1 = 4;

    vector<clause> C1 = { // (x1 || !x0) && (!x0 || !x1) && (x0 || x2) && (!x1 || !x2) && (x0 || x3)
        {var(1, 0), var(0, 1)},
        {var(0, 1), var(1, 1)},
        {var(0, 0), var(2, 0)},
        {var(1, 1), var(2, 1)},
        {var(0, 0), var(3, 0)},
    };

    tie(ret, ass) = solve_2SAT(V1, C1);

    assert(ret); // x0 = 0, x1 = 0, x2 = 1, x3 = 1
    
    forall(i, 0, V1)
        cout<<"x"<<i<<" = "<<ass[i]<<"\n";
    
    assert(verify_2SAT(C1, ass));


    // test 2 (UNSAT)

    int V2 = 3;

    vector<clause> C2 = { // (x0 || x1) && (x0 || !x1) && (!x0 || x2) && (!x0 || !x2)
        {var(0, 0), var(1, 0)},
        {var(0, 0), var(1, 1)},
        {var(0, 1), var(2, 0)},
        {var(0, 1), var(2, 1)},
    };

    tie(ret, ass) = solve_2SAT(V2, C2);

    assert(!ret); // impossibile
}