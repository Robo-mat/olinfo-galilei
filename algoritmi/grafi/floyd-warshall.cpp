/*
Algoritmo di Floyd-Warshall per determinare la distanza minima tra ogni coppia di nodi in un grafo

Difficoltà: ***
Importanza: **

Teoria:
 - https://training.olinfo.it/cph.pdf#page=139

Problemi:
 - https://cses.fi/problemset/task/1672
*/

#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using ll = long long;
using vl = vector<ll>;

const ll INF = 1e12+10;

vector<vl> D;
int N;

void floyd_warshall() {
    forall(k, 0, N){
        forall(i, 0, N) {
            forall(j, 0, N) {
                D[i][j] = min(D[i][j], D[i][k]+D[k][j]);
            }
        }
    }
}

int main() {

    int M, Q;
    cin>>N>>M>>Q;

    D.assign(N, vl(N, INF));

    forall(i, 0, N)
        D[i][i] = 0;

    ll a,b,c;
    forall(i, 0, M){
        cin>>a>>b>>c;
        a--, b--;
        D[a][b] = D[b][a] = min(D[a][b], c);
    }

    floyd_warshall();
}
