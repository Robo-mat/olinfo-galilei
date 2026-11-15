/*
Small to large per DP/query offline su alberi in O(NlogN)
Rimuove un fattore log rispatto all'implementazione classica
usando una ds globale con update e query in O(1) (in questo caso l'array delle frequenze)

Difficoltà: ****
Importanza: ***

Teoria:
 - https://wiki.olinfo.it/2024/tree_decomposition.pdf (prima parte)

Problemi:
 - vedi small2large-Nlog2N.cpp
*/

#include <bits/stdc++.h>

#define sz(x) (int)(x).size()

using namespace std;

using vi = vector<int>;

vi S;
vector<vi> ST;

vector<vi> G;
vi C;
vi ans;

// ds globale
// può essere qualunque cosa
vi V;
int cnt = 0;

void add(int c) {
    if(V[c]==0) cnt++;
    V[c]++;
}

void remove(int c) {
    if(V[c]==1) cnt--;
    V[c]--;
}

void dfs_size(int v, int p) {
    S[v] = 1;
    for(int c:G[v]){
        if(c==p) continue;
        dfs_size(c, v);
        S[v] += S[c];
    }
}

void dfs(int v, int p, bool h) {

    int hc = -1;

    for(int c:G[v]) {
        if(c == p) continue;
        if(hc == -1 || S[c] > S[hc])
            hc = c;
    }

    for(int c:G[v]) {
        if(c == p || c==hc) continue;
        dfs(c, v, 0);
    }

    if(hc != -1) {
        dfs(hc, v, 1);
        swap(ST[v], ST[hc]);
    }

    for(int c:G[v]) {
        if(c == p || c == hc) continue;
        
        for(int i:ST[c]) {
            ST[v].push_back(i);
            add(C[i]);
        }
    }

    add(C[v]);
    ST[v].push_back(v);

    ans[v] = cnt;

    if(!h) {
        for(int i:ST[v])
            remove(C[i]);
    }
}

int main() {

    int N;
    cin>>N;

    C.resize(N);
    G.resize(N);
    V.resize(N);
    ST.resize(N);
    S.resize(N);

    ans.resize(N);

    map<int, int> Mp; // index compression

    for(int &c:C) {
        cin>>c;
        if(Mp.count(c)) {
            c = Mp[c];
        } else {
            int nc = Mp.size();
            Mp[c] = nc;
            c = nc;
        }
    }

    int a, b;
    for(int i=0; i<N-1; i++) {
        cin>>a>>b;
        a--,b--;
        G[a].push_back(b);
        G[b].push_back(a);
    }

    dfs_size(0, -1);

    dfs(0, -1, 0);

    for(int i:ans)
        cout<<i<<" ";
    cout<<"\n";
}