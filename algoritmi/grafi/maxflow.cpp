/*
Edmonds-Karp per maxflow/mincut

Difficoltà: ****
Importanza: ***

teoria:
 - https://cp-algorithms.com/graph/edmonds_karp.html
 - https://wiki.olinfo.it/it/2026/stage/2 (lezione sui flussi)

problemi:
 - vedi il link della wiki
*/

#include <bits/stdc++.h>
 
using namespace std;
 
using ll = long long;
 
using vi = vector<int>;
 
using aii = array<int, 2>;
using all = array<ll, 2>;

constexpr ll INF = 1e16;

struct edge {
    int a, b;
    ll c, cur;

    edge(int a, int b, ll c): a(a), b(b), c(c), cur(0) {}

    int other(int i) {
        return a+b-i;
    }

    ll res(int i) {
        return i==a ? c-cur : cur; 
    }

    void upd(int i, ll x) {
        i==a? cur+=x : cur-=x;
    }
};

struct maxflow {

    int N;

    vector<edge> &E;
    vector<vi> &G; // indici degli archi
    vi P;

    int s, t;

    maxflow(int N, int s, int t, vector<vi> &G, vector<edge> &E): N(N), E(E), G(G), s(s), t(t) {
        P.resize(N);
    }

    ll bfs() {

        P.assign(N, -1);
        P[s] = N;

        queue<all> Q;
        Q.push({s, INF});

        while(!Q.empty()) {
            auto [v, fl] = Q.front();
            Q.pop();

            //cerr<<v<<" "<<fl<<"\n";

            for(int e:G[v]) {
                int c = E[e].other(v);
                ll nfl = min(fl, E[e].res(v));
 
                if(P[c]==-1 && nfl > 0) {
                    P[c] = e;

                    if(c == t)
                        return nfl;

                    Q.push({c, nfl});
                }
            }
        }

        return -1;
    }

    ll run() {

        ll res = 0;
        ll nfl = 0;

        while((nfl=bfs()) > 0) {
            res += nfl;

            int v = t;
            while(v != s) {
                int e = P[v];
                v = E[e].other(v);
                E[e].upd(v, nfl);
            }

            //cerr<<"\n\n";
        }

        return res;
    };
};
 
int main() {
 
    int N, M;
    cin>>N>>M;
 
    vector<vi> G(N);
    vector<edge> E;
 
    int a, b;
    ll w;
 
    for(int i=0; i<M; i++) {
        cin>>a>>b>>w;
        a--, b--;
        E.emplace_back(a, b, w);
        G[a].push_back(i);
        G[b].push_back(i);
    }
 
    maxflow MF(N, 0, N-1, G, E);
 
    ll ans = MF.run();
 
    cout<<ans<<"\n";
}