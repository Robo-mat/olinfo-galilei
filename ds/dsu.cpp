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
        return (R[v] == v)? v:R[v]=find(R[v]);
    }

    bool merge(int a, int b){
        a = find(a);
        b = find(b);
        if(a == b) return 0;
        R[a] = b;
        return 1;
    }
};

struct DSU2 { // versione modificata: aggiunge size() e merge con controllo
    int N;
    vi T; // T[i] e' il parent se i non e' radice altrimenti il negativo del numero di elementi nell'albero

    DSU2(int N): N(N) {
        T.assign(N, -1);
    }

    int find(int v){
        return (T[v]<0)? v : T[v]=find(T[v]);
    }

    int size(int v){
        return -T[find(v)];
    }

    bool merge(int a, int b){
        a = find(a);
        b = find(b);
        if(a == b) return 0;

        if(T[a] > T[b]) swap(a, b); // if(size(a) < size(b))

        T[a] += T[b];
        T[b] = a;
        return 1;
    }
};


struct dsu_rollback {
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
        return R[i]<0? i : find(R[i]); // a quanto pare è meglio non fare path compression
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
        R[a] = ra, R[b] = rb;
    }
};


struct edge {
    int s, e;
    ll w;

    bool operator<(const edge &other) const {
        return w < other.w;
    }
};

pair<vi, ll> kruskal(int N, int M, vector<edge> &E){

    sort(E.begin(), E.end());

    DSU dsu(N);

    vi res;
    ll sum = 0;

    for(int i=0; i<M; i++){
        if(dsu.merge(E[i].s, E[i].e)){
            res.push_back(i);
            sum += E[i].w;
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
    vector<edge> E = { {0, 1, 2}, {1, 2, 1}, {2, 3, 1}, {3, 4, 1}, {4, 0, 1} };

    auto [res, sum] = kruskal(N, M, E);
    assert(res.size() == N-1 && sum == 4);
}