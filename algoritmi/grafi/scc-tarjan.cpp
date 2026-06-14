/*
Algoritmo alternativo per SCC

Difficoltà: ***
Importanza: **

teoria:
 - https://cp-algorithms.com/graph/strongly-connected-components.html

problemi:
 - vedi scc-kosaraju.cpp
*/

#include <bits/stdc++.h>

using namespace std;

using vi = vector<int>;

vector<vi> G;
int N;

pair<vi, int> SCC(){
    vi low(N, -1), scc(N, -1);
    stack<int> S;
    vector<bool> inS(N);

    int ncc = 0;
    int idx = 0;
    auto dfs = [&](auto dfs, int n) -> void {

        int myidx = idx++;
        low[n] = myidx;

        inS[n] = 1;
        S.push(n);

        for(int c:G[n]){
            if(low[c] == -1){
                dfs(dfs, c);
                low[n] = min(low[n], low[c]);
            } else if(inS[c]){
                low[n] = min(low[n], low[c]);
            }
        }

        if(low[n] == myidx){
            
            while(S.top()!=n){
                scc[S.top()] = ncc;
                inS[S.top()] = 0;
                S.pop();
            }
            
            scc[n] = ncc;
            inS[n] = 0;
            S.pop();
            ncc++;
        }

        return;
    };

    for(int i=0; i<N; i++)
        if(low[i] == -1) dfs(dfs, i);
    
    return {scc, ncc};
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

    auto [scc, ncc] = SCC();

    assert(ncc == 3);
    assert(scc[0] == scc[2] && scc[1] == scc[2] && scc[2] == scc[3]);
    assert(scc[4] == scc[5] && scc[4] != scc[0]);
    assert(scc[6] != scc[4] && scc[6] != scc[0]);
}