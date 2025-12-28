#include <bits/stdc++.h>

using namespace std;

using aii = array<int, 2>;

using vi = vector<int>;

int N, M;
vector<vi> G;

void find_low(int s, vi &low, vi &tin) {
    low.assign(N, -1);
    tin.assign(N, -1);

    int t = 0;

    auto dfs = [&](auto dfs, int v) -> bool {
        if(tin[v] == -1) return 1;

        low[v] = tin[v] = t++;

        for(int c:G[v]) {
            bool ret = dfs(dfs, v);
            low[v] = min(low[v], ret? low[c] : tin[c]);
        }
    };

    dfs(dfs, s);
}

vector<aii> find_bridges() {
    
    vector<aii> B;

    vi tin(N, -1);
    vi low(N, -1);

    int t = 0;

    auto dfs = [&](auto dfs, int v, int p) -> bool {
        if(tin[v] != -1) return 0;
    
        low[v] = tin[v] = t++;

        for(int c:G[v]) {
            bool ret = dfs(dfs, c, v);
            low[v] = min(low[v], ret? low[c] : tin[c]);
        }

        if(p != -1 && low[v] == tin[v])
            B.push_back({v, p});
        
        return 1;
    };

    dfs(dfs, 0, -1);

    return B;
}

vi find_artpoints() {

    vi A;

    vi tin(N, -1);
    vi low(N, -1);

    int t = 0;

    auto dfs = [&](auto dfs, int v, int p) -> bool {
        if(tin[v] != -1) return 0;
    
        low[v] = tin[v] = t++;

        bool is_art = 0;
        int nc = 0;

        for(int c:G[v]) {
            bool ret = dfs(dfs, c, v);

            if(ret) {
                if(low[c] >= tin[v]) is_art = 1;
                low[v] = min(low[v], low[c]);
                nc++;
            } else 
                low[v] = min(low[v], tin[c]);
        }

        if(is_art && (p!=-1 || nc>1))
            A.push_back(v);
        
        return 1;
    };

    dfs(dfs, 0, -1);

    /* println("{}", tin);
    println("{}", low); */

    return A;
}

int main() {

    cin>>N>>M;

    G.resize(N);

    int a, b;
    for(int i = 0; i<M; i++) {
        cin>>a>>b;
        a--, b--;
        G[a].push_back(b);
        G[b].push_back(a);
    }

    auto A = find_artpoints();
    
    cout<<A.size()<<"\n";
    for(int v:A)
        cout<<v+1<<" ";
    cout<<"\n";
}