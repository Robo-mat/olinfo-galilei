/*
Edmonds-Karp per maxflow/mincut
Complessità: O(N*M^2)

Difficoltà: ****
Importanza: ***

Teoria:
 - https://cp-algorithms.com/graph/edmonds_karp.html
 - https://wiki.olinfo.it/it/2026/stage/2 (lezione sui flussi)

Problemi:
 - https://cses.fi/problemset/task/1694/
 - vedi il link della wiki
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
    vector<pedge> par;
    vl fl;

    maxflow(int N, int s, int t, vector<vector<pedge>> &G): N(N), s(s), t(t), G(G) {}

    bool bfs() {
        
        par.assign(N, nullptr);
        fl.assign(N, inf);

        queue<int> Q;
        Q.push(s);

        while(!Q.empty()) {
            int v = Q.front();
            Q.pop();

            if(v == t) break;

            for(auto e:G[v]) {
                auto [c, cap, _] = e->get(v);

                if(cap == 0 || par[c]) continue;

                par[c] = e;
                fl[c] = min(fl[v], cap);
                Q.push(c);
            }
        }

        return par[t];
    }
    
    ll run() {
        ll flow = 0;

        while(bfs()) {
            flow += fl[t];
            
            int v = t;

            while(v != s) {
                auto [u, cap, capr] = par[v]->get(v);
                
                cap += fl[t];
                capr -= fl[t];
                
                v = u;
            }
        }

        return flow;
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