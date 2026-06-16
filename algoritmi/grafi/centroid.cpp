/*
Centroid decomposition

Difficoltà: ****
Importanza: ***

teoria:
 - https://cp-algorithms.com/graph/centroid_decomposition.html
 - https://wiki.olinfo.it/2024/tree_decomposition.pdf

problemi:
 - https://training.olinfo.it/task/ois_tournaments
*/

#include <bits/stdc++.h>

using namespace std;

using vi = vector<int>;
using vb = vector<bool>;

struct centroid {
    int N;
    vector<vi> &G;

    vi P; // parent (nell'albero dei centroid)
    vi S; // size (provvisoria)
    vb V; // visited

    centroid(int N, vector<vi> &G): N(N), G(G) {
        P.resize(N);
        S.resize(N);
        V.resize(N);
        
        build(0, -1);
    }

    int build(int v, int p) {
        dfs_sz(v, p);
        
        int cen = find_centroid(v, p, S[v]);
        
        V[cen] = 1;
        P[cen] = p;

        vi ch;

        for(int u:G[cen]) {
            if(V[u]) continue;
            ch.push_back(build(u, cen));
        }
        
        // se necessario processa le informazioni di ogni figlio in ch

        return cen;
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
                if(c == p || V[c]) continue;
                
                if(S[c] > n/2) {
                    p = v; v = c; // muovo in c
                    found = 0;
                    break;
                }
            }
        }

        return v;
    };
};

int main() {
    
}