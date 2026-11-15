/*
Push-Relebel per maxflow/mincut
Complessità: O(N^3) (grafi densi) / O(N^2.5) (grafi con M~N)

Difficoltà: ****
Importanza: **

teoria:
 - https://cp-algorithms.com/graph/push-relabel.html
 - https://cp-algorithms.com/graph/push-relabel-faster.html

problemi:
 - vedi maxflow-edkarp.cpp
*/

#include <bits/stdc++.h>

#define ssize(x) (int)(x).size()

using namespace std;

using ll = long long;

using vi = vector<int>;
using vl = vector<ll>;

constexpr ll inf = 1e17;

struct edge {
    int a, b;
    ll cap, capr;

    edge() {}
    edge(int a, int b, ll cap): a(a), b(b), cap(cap), capr(0) {}

    tuple<int, ll&, ll&> get(int v) {
        if(v == a) return {b, cap, capr};
        if(v == b) return {a, capr, cap};
        assert(0);
    }
};

using pedge = edge*;

struct maxflow {
    int N;
    int s, t;
    
    vector<vector<pedge>> &G;
    vi h;
    vl x;

    maxflow(int N, int s, int t, vector<vector<pedge>> &G): N(N), s(s), t(t), G(G) {}

    void push(int u, pedge e) {
        auto [v, cap, capr] = e->get(u);
        ll fl = min(cap, x[u]);
        cap -= fl;
        capr += fl;
        x[u] -= fl;
        x[v] += fl;
    }

    void relabel(int v) {
        int hh = 2*N;
        for(auto e:G[v]) {
            auto [c, cap, _] = e->get(v);
            if(cap > 0) hh = min(hh, h[c]+1);
        }
        if(hh != 2*N) h[v] = hh;
    }

    vi findmax() {
        vi mx;
        for(int i=0; i<N; i++) {
            if(i == s || i == t || x[i]==0) continue;
            
            if(!mx.empty() && h[i] > h[mx[0]])
                mx.clear();
            if(mx.empty() || h[mx[0]]==h[i])
                mx.push_back(i);
        }
        return mx;
    }
    
    ll run() {
        h.assign(N, 0);
        h[s] = N;

        x.assign(N, 0);
        x[s] = inf;

        for(auto e:G[s]) {
            push(s, e);
        }

        vi cur;
        
        while(!(cur = findmax()).empty()) {
            for(int v:cur) {
                bool p = 0;

                for(auto e:G[v]) {
                    auto [c, cap, _] = e->get(v);
                    if(cap>0 && h[v]==h[c]+1)
                        push(v, e), p = 1;
                }

                if(!p) {
                    relabel(v);
                    break;
                }
            }
        }

        return x[t];
    }
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int N, M;
    cin>>N>>M;
 
    vector<vector<pedge>> G(N);
    vector<edge> E(M);
 
    int a, b;
    ll w;
 
    for(int i=0; i<M; i++) {
        cin>>a>>b>>w;
        a--, b--;
        E[i] = {a, b, w};
        G[a].push_back(&E[i]);
        G[b].push_back(&E[i]);
    }
 
    maxflow MF(N, 0, N-1, G);
 
    ll ans = MF.run();
 
    cout<<ans<<"\n";
}