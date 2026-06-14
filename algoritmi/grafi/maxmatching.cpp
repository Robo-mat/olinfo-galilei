/*
Maximum matching in un grafo bipartito, collegato a minimum vertex cover e maximum independent set

Difficoltà: ****
Importanza: **

teoria:
 - https://cp-algorithms.com/graph/kuhn_maximum_bipartite_matching.html

problemi:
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
        cout<<i<<" "<<M[i]<<" "<<C[i]<<"\n";

    assert(mcnt == 3);
    assert(M[0] == 1 && M[1] == 0);
}