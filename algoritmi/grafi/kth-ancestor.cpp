/*
kth ancestor (k-esimo antenato): dato un albero, trova il nodo a cui si arriva
percorrendo k archi in direzione della radice dal nodo i

Difficoltà: ***
Importanza: ***

teoria:
 - https://training.olinfo.it/cph.pdf#page=173

problemi:
 - https://training.olinfo.it/task/ois_treeancestor
*/

#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using vi = vector<int>;

vector<vi> G;
int N;

int log2(int n) {
    return 31 - __builtin_clz(n);
}

struct binary_lifting {
    int N;
    vector<vi> ST; // sparse table

    binary_lifting() {}
    binary_lifting(int n, const vi &P) {
        init(n, P);
    }

    void init(int n, const vi &P) {
        N = n;
        
        int l=1;
        for(; (1<<l)<N; l++);

        ST.assign(N, vi(l+1));
        forall(i, 0, N)
            ST[i][0] = P[i];
        
        forall(p, 0, l) {
            forall(i, 0, N) {
                if(ST[i][p] == -1) ST[i][p+1] = -1;
                else ST[i][p+1] = ST[ST[i][p]][p];
            }
        }
    }

    int kth_ancestor(int n, int k) {
        while(k>0 && n!=-1) {
            int l = log2(k);
            n = ST[n][l];
            k -= 1<<l;
        }
        return n;
    }
};

void dfs(vi &P, int v, int p) {
    P[v] = p;
    
    for(int c:G[v]){
        if(c==p) continue;
        dfs(P, c, v);
    }
}

int main() {

    N = 8;
    G = {
        {1, 2},
        {0, 3, 4},
        {0,},
        {1, 5, 6},
        {7,},
        {},
        {},
        {},
    };

    vi P(N);
    dfs(P, 0, -1); // P[0] puo' essere 1 o -1

    binary_lifting BL(N, P);

    assert(BL.kth_ancestor(6, 3) == 0);
    assert(BL.kth_ancestor(6, 4) == -1);
}
