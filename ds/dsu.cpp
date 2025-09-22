#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using vi = vector<int>;

struct edge {
    int s, e;
    ll w;

    bool operator<(const edge &other) const {
        return w < other.w;
    }
};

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