/*
Dinic per maxflow/mincut in O(N^2M) o O(Msqrt(N))

Difficoltà: ****
Importanza: **

teoria:
 - https://cp-algorithms.com/graph/edmonds_karp.html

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
    vi dist, pt;

    maxflow(int N, int s, int t, vector<vector<pedge>> &G): N(N), s(s), t(t), G(G) {}

    ll phase() {
        pt.assign(N, 0);
        dist.assign(N, 2*N);

        dist[s] = 0;

        queue<int> Q;
        Q.push(s);

        while(!Q.empty()) {
            int v = Q.front();
            Q.pop();

            for(auto e:G[v]) {
                auto [c, cap, _] = e->get(v);

                if(cap == 0) continue;

                if(dist[c] > dist[v]+1) {
                    dist[c] = dist[v] + 1;
                    Q.push(c);
                }
            }
        }

        auto dfs = [&](auto dfs, int v, ll mn) -> ll {
            if(v == t) return mn;

            for(; pt[v]<ssize(G[v]); pt[v]++) {
                auto [c, cap, capr] = G[v][pt[v]]->get(v);

                if(cap == 0 || dist[c]!=dist[v]+1) continue;

                ll ret = dfs(dfs, c, min(mn, cap));

                if(ret == -1) continue;

                cap -= ret;
                capr += ret;
                return ret;
            }

            return -1;
        };
        
        ll flow = 0, cur;
        while((cur = dfs(dfs, s, inf)) != -1) flow+=cur;
        
        return flow;
    }

    ll run() {
        ll flow=0, cur;

        while((cur = phase()) > 0) flow += cur;

        return flow;
    }
};

int main() {
 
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