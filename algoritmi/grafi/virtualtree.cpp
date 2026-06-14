/*
Virtual tree / Auxiliary tree
Per rispondere a query su sottoinsiemi dei nodi di un albero

The set of vertices of the Auxiliary Tree corresponding to S will be
the minimal set P such that S ⊆ P and P is closed under the LCA operation.

Difficoltà: ****
Importanza: **

teoria:
 - https://codeforces.com/blog/entry/140066

problemi:
 - https://codeforces.com/contest/613/problem/D
 - https://training.olinfo.it/task/iiot_butea
 - vedi il blog di cf
*/

#include <bits/stdc++.h>

using namespace std;

#ifdef DEBUG
    #define debug(...) println(clog, __VA_ARGS__)
#else
    #define debug(...)
#endif

#define forall(i, s, e) for(int i=(s); i<(e); i++)

#define range(x) (x).begin(), (x).end()

using vi = vector<int>;

int N;
vector<vi> G, g;

struct LCA {
    vector<vi> up;

    vi tin, tout;
    int t;

    int H;

    void init(int rt=0) {
        for(H=1; (1<<H)<N; H++);
        H++;

        up.assign(H, vi(N));
        
        tin.resize(N);
        tout.resize(N);
        t = 0;

        dfs(rt, rt);
    }

    void dfs(int v, int p) {
        up[0][v] = p;

        forall(h, 1, H)
            up[h][v] = up[h-1][up[h-1][v]];

        tin[v] = t++;

        for(int c:G[v]) {
            if(c == p) continue;
            dfs(c, v);
        }

        tout[v] = t;
    }

    bool anc(int a, int b) {
        return tin[a]<=tin[b] && tout[b]<=tout[a];
    }

    int query(int a, int b) {
        if(anc(a, b)) return a;
        if(anc(b, a)) return b;

        int h = H-1;
        while(!anc(up[0][a], b)) {
            for(; anc(up[h][a], b); h--);
            a = up[h][a];
        }

        return up[0][a];
    }
};

LCA lca;

vi build(int K, const vi &X) {

    vi Y(range(X));

    sort(range(Y), [&](int a, int b){ return lca.tin[a] < lca.tin[b]; });

    forall(i, 0, K-1) {
        Y.push_back(lca.query(Y[i], Y[i+1]));
    }
    
    sort(range(Y), [&](int a, int b){ return lca.tin[a] < lca.tin[b]; });
    
    Y.erase(unique(range(Y)), Y.end());

    stack<int> S;

    for(int v:Y) {

        while(!S.empty() && !lca.anc(S.top(), v))
            S.pop();

        if(!S.empty())
            g[S.top()].push_back(v);

        S.push(v);

        g[v].clear();
    }

    return Y;
}

int main() {

    N = 8;
    G = {
        {1, 2},
        {3, 5},
        {4},
        {},
        {6, 7},
        {},
        {},
        {},
    };

    g.resize(N);

    lca.init();

    int K = 3;
    vi X = {6, 5, 3};

    auto Y = build(K, X);

    debug("X {}", X);
    debug("Y {}", Y);
    debug("g {}", g);
}