/*
Sparse table per query su funzioni associative
e idempotenti (non reversibili, altrimenti è sufficiente un prefix sum array)

Difficoltà: **
Importanza: ****

Teoria:
 - pdf di Carlin, pag. 31
 - https://cp-algorithms.com/data_structures/sparse-table.html

Problemi:
 - https://training.olinfo.it/task/preoii_biliardino
 - https://cses.fi/problemset/task/1647
*/

#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using ll =long long;
using vl = vector<ll>;

int log2(int n){
    return 31 - __builtin_clz(n);
}

struct sparse_table {
    vector<vl> M;

    sparse_table() {}
    sparse_table(int N, const vl &V){
        init(N, V);
    }

    void init(int N, const vl &V){
        int P = log2(N);
        M.assign(N, vl(P+1));

        forall(i, 0, N)
            M[i][0] = V[i];
        
        forall(p, 1, P+1){
            int p2 = 1<<p;
            forall(i, 0, N-p2+1)
                M[i][p] = min(M[i][p-1], M[i + p2/2][p-1]);
        }
    }

    ll getmin(int l, int r){
        int p = log2(r-l);
        return min(M[l][p], M[r - (1<<p)][p]);
    }
};

int main(){

    int N = 5;
    vl V = {1,2,3,4,5};

    sparse_table M(N, V);

    assert(M.getmin(1, 4) == 2);
}