/*
Simulated annealing per trovare soluzioni approssimate a problemi difficili (es. TSP)

Difficoltà: ***
Importanza: *

Teoria:
 - https://cp-algorithms.com/num_methods/simulated_annealing.html

Problemi:
 - boh
*/

#include <bits/stdc++.h>

using namespace std;

using ft = double;

mt19937 rng(31415);

struct state { // da implementare

    struct edit {
        // ...
    };

    // ...

    edit *ed;

    state() {}

    ft eval() { // funzione da minimizzare
        return 1.0;
    }
    
    ft random_change() {
        ed = new edit();
        return 1;
    }

    void rollback() {
        if(!ed) return;

        ed = nullptr;
    }
};

bool P(ft E_old, ft E_new, ft T) {
    ft pr = exp((E_old - E_new)/T);

    if(pr > 1) return 1;

    bernoulli_distribution dis(pr);
    return dis(rng);
}

state sim() {
    
    state S;
    ft E = S.eval();

    pair<ft, state> B = {E, S};
    
    ft T = 10000;
    ft U = 0.998;
    
    while(T > 1) {
        
        ft E_new = S.random_change();

        if(P(E, E_new, T)) {
            E = E_new;
            
            if(E < B.first) B = {E, S};

        } else {
            S.rollback();
        }

        T *= U;
    }

    return B.second;
}

