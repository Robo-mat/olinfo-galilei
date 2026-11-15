/*
Maximum matching, minimum vertex cover e maximum independent set in un grafo bipartito

Difficoltà: ****
Importanza: ***

Teoria:
 - https://cp-algorithms.com/graph/kuhn_maximum_bipartite_matching.html
 - https://tryalgo.org/en/matching/2016/08/05/konig/

Problemi:
 - https://cses.fi/problemset/task/1696
 - https://training.olinfo.it/task/ois_airstrike
 - https://training.olinfo.it/task/ois_maxislands
*/

#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using vi = vector<int>;
using vb = vector<bool>;

int N;
vector<vi> G;

pair<int, vi> kuhn(vb &C, bool c) { // C[i] = colore del nodo i, c = colore di partenza
    
    vi V(N, -1);
    vi M(N, -1);

    auto dfs = [&](auto dfs, int v, int it) -> bool {
        if(V[v] == it) return 0;
        V[v] = it;

        for(int c:G[v]) { // così è più veloce (cerca prima un match facile)
            if(M[c] == -1) {
                M[c] = v;
                M[v] = c;
                return 1;
            }
        }

        for(int c:G[v]) {
            if(dfs(dfs, M[c], it)) {
                M[c] = v;
                M[v] = c;
                return 1;
            }
        }

        return 0;
    };

    int cnt = 0;
    forall(v, 0, N) {
        if(C[v] != c) continue;
        if(M[v] != -1) continue;
        cnt += dfs(dfs, v, v);
    }

    return {cnt, M};
}

pair<vi, vi> find_vc_is(vb &C, vi &M) {

    vb Z(N);
    
    auto dfs = [&](auto dfs, int v) -> void {
        if(v == -1 || Z[v]) return;
        Z[v] = 1;

        if(C[v]) {
            dfs(dfs, M[v]);
            return;
        }
        
        for(int c:G[v]) {
            if(c == M[v]) continue;
            dfs(dfs, c);
        }
    };

    forall(i, 0, N) {
        if(C[i] == 0 && M[i] == -1)
            dfs(dfs, i);
    }

    vi V, I;
    forall(i, 0, N) {
        if(C[i] ^ Z[i]) I.push_back(i);
        else V.push_back(i);
    }

    return {V, I};
}

pair<int, vb> divide() { // divide il grafo bipartito in due sezioni
    vb V(N);
    vb C(N);
    
    int cnt = 0;

    auto dfs = [&](auto dfs, int v, bool c) -> bool { 
        if(V[v]) return C[c] == c;
        V[v] = 1;
        C[v] = c;

        cnt += c;

        for(int u:G[v])
            if(!dfs(dfs, u, !c)) return 0;
        
        return 1;
    };

    forall(i, 0, N) {
        if(V[i]) continue;
        bool res = dfs(dfs, i, 0);
        if(!res) return {-1, {}};
    }
    
    return {cnt, C};
}

int main() {

    N = 8;

    G = {
        {1},
        {0},
        {3,5},
        {2,4},
        {3},
        {2,6},
        {5},
        {},
    };

    auto [cnt, C] = divide();

    if(cnt == -1) return 0;
    
    auto [mcnt, M] = kuhn(C, cnt <= N/2);

    forall(i, 0, N)
        if(M[i] < i) cout<<i<<" "<<M[i]<<"\n";

    assert(mcnt == 3);
    assert(M[0] == 1 && M[1] == 0);

    auto [V, I] = find_vc_is(C, M);

    assert(ssize(V) == mcnt);
    assert(ssize(I) == N - mcnt);
}