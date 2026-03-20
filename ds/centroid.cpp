#include <bits/stdc++.h>

using namespace std;

using vi = vector<int>;
using vb = vector<bool>;

struct centroid {
    int N;
    vector<vi> &G;

    vi P, S; // parent, size
    vb V; // visited

    centroid(int N, vector<vi> &G): N(N), G(G) {
        P.resize(N);
        S.resize(N);
        V.resize(N);
        build(0, -1);
    }

    void build(int v, int p) {
        dfs_sz(v, p);
        
        int cen = find_centroid(v, p, S[v]);
        
        V[cen] = 1;
        P[cen] = p;

        for(int u:G[cen])
            if(!V[u]) build(u, cen);
    };

    void dfs_sz(int v, int p) { // calcola la size
        S[v] = 1;

        for(int c:G[v]) {
            if(c == p || V[c]) continue;

            dfs_sz(c, v);
            S[v] += S[c];
        }
    };

    int find_centroid(int v, int p, int n) {
        bool found = 0;
        
        while(!found) {
            found = 1;
            for(int c:G[v]) {
                if(c == p || V[c] || S[c] <= n/2) continue;
                
                p = v; v = c;
                found = 0;
                break;
            }
        }

        return v;
    };
};