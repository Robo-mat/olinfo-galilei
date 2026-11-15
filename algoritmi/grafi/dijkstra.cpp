/*
Algoritmo di Dijkstra per SSSP (Single Source Shortest Path) in un grafo senza pesi negativi

Difficoltà: ***
Importanza: ****

Teoria:
 - dappertutto
 - https://training.olinfo.it/cph.pdf#page=136

Problemi:
 - https://training.olinfo.it/task/dijkstra
 - https://cses.fi/problemset/task/1195
 - https://training.olinfo.it/task/movingfaster
*/

#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using all = array<ll, 2>;

const int INF = INT_MAX;

int N;
vector<vector<all>> G;

vector<ll> dijkstra(int s){
    vector<ll> D(N, INF);
    D[s] = 0;

    priority_queue<all> pq;
    pq.push({0, s});

    while(!pq.empty()){

        auto [d, n] = pq.top();
        pq.pop();

        d *= -1;

        if(d != D[n]) continue;

        for(auto [c, w]: G[n]){
            if(D[c] > d + w){
                D[c] = d + w;
                pq.push({-D[c], c});
            }
        }
    }
    return D;
}

int main(){

    N = 5;
    G = { // { nodo, peso }
        { {1, 2}, {2, 4} }, // 0 -2-> 1 ; 0 -4-> 2
        { {2, 1} },         // 1 -1-> 2
        { {3, 4}, {4, 6} }, // 2 -4-> 3 ; 2 -6-> 4
        { {4, 1} },         // 3 -1-> 4
        {}
    };

    auto D = dijkstra(1);
    assert(D[4] == 6);
}