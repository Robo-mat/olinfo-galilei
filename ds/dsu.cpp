/*
DSU, DSU con rollback, MST (algoritmo di Kruskal)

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

struct DSU {
    int N;
    vi R;

    DSU(int N): N(N) {
        R.resize(N);
        iota(R.begin(), R.end(), 0);
    }

    int find(int v){
        return (R[v] == v)? v : R[v]=find(R[v]);
    }

    bool merge(int a, int b){
        a = find(a);
        b = find(b);
        if(a == b) return 0;
        R[a] = b;
        return 1;
    }
};

struct DSU2 { // versione modificata: union by size
    int N;
    vi R; // R[i] è il parent se i non è radice altrimenti il negativo del numero di elementi nell'albero
          // se R[i] è negativo allora i è radice
    
    DSU2(int N): N(N) {
        R.assign(N, -1);
    }

    int find(int v){
        return (R[v]<0)? v : R[v]=find(R[v]);
    }

    int size(int v){
        return -R[find(v)];
    }

    bool merge(int a, int b){
        a = find(a);
        b = find(b);
        if(a == b) return 0;

        if(R[a] > R[b]) swap(a, b); // if(size(a) < size(b))

        R[a] += R[b];
        R[b] = a;
        return 1;
    }
};


struct dsu_rollback { // aggiunge rollback tenendo uno stack di modifiche
    struct edit {
        int a, ra, b, rb;
    };

    int N;
    vi R;
    stack<edit> E;

    dsu_rollback(int N) {
        R.resize(N, -1);
    };

    int find(int i) {
        return R[i]<0? i : find(R[i]); // fare path compression è scomodo
    }

    void merge(int a, int b) {
        a = find(a);
        b = find(b);

        if(a == b) {
            E.emplace(-1, -1, -1, -1);
            return;
        }

        if(R[a] > R[b]) swap(a, b);

        E.emplace(a, R[a], b, R[b]);

        R[a] += R[b];
        R[b] = a;
    }

    void rollback() {
        auto [a, ra, b, rb] = E.top();
        if(a == -1) return;
        R[a] = ra, R[b] = rb;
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