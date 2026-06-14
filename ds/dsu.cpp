/*
DSU, DSU con rollback, MST (algoritmo di Kruskal)

Difficoltà: **
Importanza: ****

teoria:
 - https://training.olinfo.it/cph.pdf#page=151 (Kruskal)
 - https://training.olinfo.it/cph.pdf#page=155 (DSU)
 - https://cp-algorithms.com/data_structures/disjoint_set_union.html

problemi:
 - https://training.olinfo.it/task/connessioni
 - https://training.olinfo.it/task/ois_vapoare
 - https://training.olinfo.it/task/sortilegio_torneo
 - https://training.olinfo.it/task/ois_funnygraph
 - https://training.olinfo.it/task/preoii_grandistazioni
*/

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using vi = vector<int>;

struct DSU { // versione modificata: union by size
    int N;
    vi P; // P[i] è il parent se i non è radice altrimenti il negativo del numero di elementi nell'albero
          // se P[i] è negativo allora i è radice
    
    DSU(int N): N(N) {
        P.assign(N, -1);
    }

    int find(int v){
        return (P[v]<0)? v : P[v]=find(P[v]);
    }

    int size(int v){
        return -P[find(v)];
    }

    bool merge(int a, int b){
        a = find(a);
        b = find(b);
        if(a == b) return 0;

        if(P[a] > P[b]) swap(a, b); // if(size(a) < size(b))

        P[a] += P[b];
        P[b] = a;
        return 1;
    }
};


struct RDSU { // aggiunge rollback tenendo uno stack di modifiche
    struct edit {
        int a, pa, b, pb;
    };

    int N;
    vi P;
    stack<edit> E;

    RDSU(int N) {
        P.resize(N, -1);
    };

    int find(int i) {
        return P[i]<0? i : find(P[i]); // meglio non fare path compression, il rollback si rompe
    }

    void merge(int a, int b) {
        a = find(a);
        b = find(b);

        if(a == b) {
            E.emplace(-1, -1, -1, -1);
            return;
        }

        if(P[a] > P[b]) swap(a, b);

        E.emplace(a, P[a], b, P[b]);

        P[a] += P[b];
        P[b] = a;
    }

    void rollback() {
        auto [a, pa, b, pb] = E.top();
        if(a == -1) return;
        P[a] = pa, P[b] = pb;
    }
};


using edge = array<ll, 3>; // {w, a, b}

pair<vi, ll> kruskal(int N, int M, vector<edge> &E){

    sort(E.begin(), E.end());

    DSU dsu(N);

    vi res;
    ll sum = 0;

    for(int i=0; i<M; i++){
        auto [w, a, b] = E[i];
        if(dsu.merge(a, b)){
            res.push_back(i);
            sum += w;
        }
    }
    
    return {res, sum};
}

int main(){

    int N = 5;

    DSU dsu(N);
    assert(dsu.find(3) == 3);

    dsu.merge(1, 2);
    dsu.merge(2, 3);
    assert(dsu.find(1) == dsu.find(3));

    int M = 5;
    vector<edge> E = { {2, 0, 1}, {1, 1, 2}, {1, 2, 3}, {1, 3, 4}, {1, 4, 0} }; // {w, a, b}

    auto [res, sum] = kruskal(N, M, E);
    assert(res.size() == N-1 && sum == 4);
}