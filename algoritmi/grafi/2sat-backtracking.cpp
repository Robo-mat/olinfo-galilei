/*
Algoritmo per 2SAT basato su backtracking (lineare) e dfs

Difficoltà: ***
Importanza: **

Teoria:
 - non esiste da nessuna parte

Problemi:
 - vedi 2sat-scc.cpp
*/

#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using vi = vector<int>;
using vb = vector<bool>;

auto var = [](int idx, bool neg) { return 2*idx + !neg; };
using clause = array<int, 2>;

pair<bool, vb> solve_2SAT(int V, const vector<clause> &C) { // V = numero di variabili
    
    // 1. grafo
    vector<vi> G(2*V);

    for(auto [v1, v2]:C) {
        G[v1^1].push_back(v2);
        G[v2^1].push_back(v1);
    }

    vector<bool> ass(V); // assignment
    vi S(V, -1); // start

    auto locked = [&](int i) { // true sse i è definitiva (sovrascriverla porta ad una contraddizione)
        return (S[i] != -1) && (ass[S[i]/2] == (S[i]&1)); // nodo già visitato e start affidabile
    };

    // 2. dfs
    auto dfs = [&](auto dfs, int v, int s) -> bool {
        
        if(locked(v/2))
            return ass[v/2] == (v&1);
        
        ass[v/2] = v&1;
        S[v/2] = s;

        for(int c:G[v]) {
            bool ret = dfs(dfs, c, s);
            if(!ret) return 0;
        }

        return 1;
    };

    forall(i, 0, V) {
        if(locked(i)) continue; // già a posto

        ass[i] = 0;
        bool res = dfs(dfs, 2*i, 2*i); // provo i = false

        if(res) continue; // no contraddizioni, a posto

        ass[i] = 1;
        res = dfs(dfs, 2*i+1, 2*i+1); // provo i = true
        
        if(!res) // doppio fallimento, impossibile
            return {0, {}};
    }

    return {1, ass};
}

bool verify_2SAT(vector<clause> &C, vb &ass) {

    auto agree = [&](int v) { return ass[v/2] == (v&1); };

    for(auto [v1, v2]:C) {
        if(! (agree(v1) || agree(v2)) )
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