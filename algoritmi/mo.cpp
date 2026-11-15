/*
Algoritmo di mo: risponde a query offline in O((q+n)sqrt(N))
Ordina le query in base al blocco a cui appartiene l'estremo sinistro degli intervalli

Difficoltà: ***
Importanza: ***

Teoria:
 - https://training.olinfo.it/cph.pdf#page=265
 - https://cp-algorithms.com/data_structures/sqrt_decomposition.html#mos-algorithm

Problemi:
 - https://cses.fi/problemset/task/1734
*/

#include <bits/stdc++.h>

using namespace std;

using vi = vector<int>;

constexpr int K = 300; // grandezza dei blocchi

using query = array<int, 3>; // {l, r, q}

struct sqrtdec {
    vi up, down;
    int N, B;

    sqrtdec(int n) {
        N = n;

        B = 1 + (N-1)/K; // ceil(N/K)
        up.resize(B);
        down.resize(B);

        up[B-1] = down.size()-N;
    }

    void add(int i, int d) {
        down[i]+=d;
        up[i/K]+=d;
    }

    int query() { // query di mex, minimo escluso
        int iu = 0;
        for(; iu<B; iu++)
            if(up[iu] <= K) break;
        
        if(iu == B) return N;

        int id = iu*K;
        while(down[id]!=0) id++;
        
        return id;
    }
};

pair<int, int> convert(const query &a) {
    int block = a[0]/K;
    return {block, (block%2)? a[1] : -a[1]};
}

vi mo(int N, vi &v, int Q, vector<query> &QS) { // risponde alle query offline

    sort(QS.begin(), QS.end(), [&](auto &a, auto &b){ return convert(a) < convert(b);});

    int l = 0, r = 0;

    vi ans(Q);

    sqrtdec SQ(N);

    for(const auto &[ql, qr, qi]:QS) {
        while(l>ql) SQ.add(v[--l], 1);
        while(r<qr) SQ.add(v[r++], 1);
        while(l<ql) SQ.add(v[l++], -1);
        while(r>qr) SQ.add(v[--r], -1);

        ans[qi] = SQ.query();
    }

    return ans;
}

int main() {

    int N = 7;
    vi v = {0, 2, 1, 4, 3, 5, 6};

    int Q = 5;
    vector<query> QS = {
        {0, 3, 0}, // ans: 3
        {1, 3, 1}, // ans: 0
        {4, 7, 2}, // ans: 0
        {0, 7, 3}, // ans: 7
        {0, 5, 4}, // ans: 5
    };

    vi ans = mo(N, v, Q, QS);
    vi exp = {3,0,0,7,5};

    assert(ans == exp);
}
