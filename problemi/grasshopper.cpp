#include <bits/stdc++.h>

#ifdef DEBUG
    #define debug(...) println(cerr, __VA_ARGS__)
#else
    #define debug(...)
#endif

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

vector<vector<int>> G;
int N, M;

vector<bool> V;
int C = 0;

void dfs(int v){

    if(V[v]) return;
    V[v] = 1;
    C++;

    for(int c:G[v])
    for(int cc:G[c]){
        dfs(cc);
    }
}

int main(){
    cin.tie(0);
    ios::sync_with_stdio(0);

    cin>>N>>M;

    G.resize(N);
    V.resize(N);

    int a, b;
    forall(i, 0, M){
        cin>>a>>b;
        G[a].push_back(b);
    }

    dfs(0);

    cout<<C<<"\n";
}