/*
SPFA: shortest path su grafi con pesi anche negativi
Utile per maxflow-mincost

Difficoltà: ***
Importanza: ***

teoria:
 - 

problemi:
 - 
*/

#include <bits/stdc++.h>

#ifdef DEBUG
    #define debug(...) println(clog, __VA_ARGS__)
#else
    #define debug(...)
#endif

using namespace std;

using ll = long long;

using vi = vector<int>;
using vl = vector<ll>;
using vb = vector<bool>;

using all = array<ll, 2>;

int N, M;
vector<vector<all>> G, Gt;

constexpr ll INF = 1e16;

bool spfa(vl &D, int st, const vb &reach) { // ritorna true se NON c'è un ciclo negativo
    D.assign(N, -INF);
    D[st] = 0;

    queue<int> Q;
    vi cnt(N);
    vb inq(N);

    Q.push(st);
    inq[st] = 1;

    while(!Q.empty()) {
        int v = Q.front();
        Q.pop();

        debug("pop {} d {}", v, D[v]);

        inq[v] = 0;

        for(auto [c, w]:G[v]) {
            if(D[c] < D[v]+w) {
                D[c] = D[v]+w;

                if(!reach[c]) continue;
                if(inq[c]) continue;

                Q.push(c);
                inq[c] = 1;

                debug("push {} d {}", c, D[c]);

                cnt[c]++;
                if(cnt[c] > N) return 0;
            }
        }
    }

    return 1;
}

vb can_reach(int end) {
    queue<int> Q;

    vb reach(N);
    reach[end] = 1;

    Q.push(end);

    while(!Q.empty()) {
        int v = Q.front();
        Q.pop();

        for(auto [c, w]:Gt[v]) {
            if(!reach[c]) {
                reach[c] = 1;
                Q.push(c);
            }
        }
    }

    return reach;
}

int main() {
    cin>>N>>M;

    G.resize(N);
    Gt.resize(N);

    int a, b;
    ll w;

    for(int i=0; i<M; i++) {
        cin>>a>>b>>w;
        a--, b--;
        G[a].push_back({b, w});
        Gt[b].push_back({a, w});
    }

    vl D;

    vb reach = can_reach(N-1);

    debug("reach {}", reach);

    bool res = spfa(D, 0, reach);

    if(res) cout<<D[N-1]<<"\n";
    else cout<<"-1\n";
}