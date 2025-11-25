#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using vi = vector<int>;
using vb = vector<bool>;

vector<vi> G, Gt;
vector<set<int>> C;

int N;

pair<vi, int> SCC() {

    vi T;
    vb V(N);

    auto dfs1 = [&](auto dfs1, int i) -> void {
        if(V[i]) return;
        V[i] = 1;

        for(int c:G[i])
            dfs1(dfs1, c);
        
        T.push_back(i);
    };

    forall(i, 0, N) dfs1(dfs1, i);

    vi scc(N);
    int ncc = 0;

    V.assign(N, 0);

    auto dfs2 = [&](auto dfs2, int i) -> void {
        if(V[i]) return;
        V[i] = 1;

        scc[i] = ncc;

        for(int c:Gt[i])
            dfs2(dfs2, c);
    };

    int j;
    for(int i=N-1; i>=0; i--){
        j = T[i];

        if(V[j]) continue;

        dfs2(dfs2, j);
        ncc++;
    }

    return {scc, ncc};
}

void buildC(int ncc, const vi &scc) {

    C.resize(ncc);

    forall(i, 0, N) {
        for(int c:G[i]) {
            if(scc[i] != scc[c])
                C[scc[i]].insert(scc[c]);
        }
    }
}

void buildT() {
    Gt.resize(N);
    forall(i, 0, N) {
        for(int c:G[i])
            Gt[c].push_back(i);
    }
}

int main() {

    N = 7;
    G = {
        {1},
        {2},
        {0,3,4},
        {0,4},
        {5},
        {4},
        {},
    };

    buildT();

    auto [scc, ncc] = SCC();

    assert(ncc == 3);
    assert(scc[0] == scc[2] && scc[1] == scc[2] && scc[2] == scc[3]);
    assert(scc[4] == scc[5] && scc[4] != scc[0]);
    assert(scc[6] != scc[4] && scc[6] != scc[0]);

    buildC(ncc, scc);
}