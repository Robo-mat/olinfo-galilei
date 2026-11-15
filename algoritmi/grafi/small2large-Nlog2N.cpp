/*
Small to large per DP/query offline su alberi in O(Nlog^2N)

Difficoltà: ***
Importanza: ***

Teoria:
 - https://wiki.olinfo.it/2024/tree_decomposition.pdf (prima parte)

Problemi:
 - https://cses.fi/problemset/task/1139
 - https://training.olinfo.it/task/subtreemode (per fullare serve la NlogN)
 - https://training.olinfo.it/task/ois_median
*/

#include <bits/stdc++.h>

#define sz(x) (int)(x).size()

using namespace std;

using vi = vector<int>;

vector<set<int>> V;
vector<vi> G;
vi C;
vi ans;

void dfs(int v, int p) {

    int hc = -1;

    for(int c:G[v]) {
        if(c == p) continue;
        dfs(c, v);
        if(hc == -1 || sz(V[c]) > sz(V[hc]))
            hc = c;
    }

    if(hc != -1)
        swap(V[hc], V[v]);

    for(int c:G[v]) {
        if(c == p || c == hc) continue;
        for(int i:V[c])
            V[v].insert(i);
    }

    V[v].insert(C[v]);

    ans[v] = sz(V[v]);
}

int main() {

    int N;
    cin>>N;

    C.resize(N);
    G.resize(N);
    V.resize(N);
    ans.resize(N);

    for(int &c:C)
        cin>>c;

    int a, b;
    for(int i=0; i<N-1; i++) {
        cin>>a>>b;
        a--,b--;
        G[a].push_back(b);
        G[b].push_back(a);
    }

    dfs(0, -1);

    for(int i:ans)
        cout<<i<<" ";
    cout<<"\n";
}