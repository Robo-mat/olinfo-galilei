/*
Nearest smaller values: nsv[i] = il più grande j<i t.c. v[j]<v[i], o -1 se tale j non esiste
Idea simile per MinK : minK[i] = indice del minimo elemento in v[i..i+K)

Difficoltà: **
Importanza: ****

Teoria:
 - pdf di Carlin, pag. 33
 - https://cses.fi/problemset/model/1645/
 - https://cp-algorithms.com/data_structures/stack_queue_modification.html

Problemi:
 - https://cses.fi/problemset/model/1645/
 - https://cses.fi/problemset/task/1142
 - https://cses.fi/problemset/task/1147
 - https://training.olinfo.it/task/zigzag
 - https://training.olinfo.it/task/tai_monete
*/

#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;
using ll = long long;

using vi = vector<int>;
using vl = vector<ll>;

vi nsv(int N, const vl &V){ // Nearest Smaller Values (sinistra, strettamente minori)

    vi M(N);
    stack<int> S;

    forall(i, 0, N){

        while(!S.empty() && V[S.top()] >= V[i])
            S.pop();
        
        M[i] = S.empty()? -1:S.top();

        S.push(i);
    }

    return M;
}

vi swmin(int N, const vl &V, int K) { // sliding window min

    vi M(N);
    deque<int> D;

    for(int i=N-1; i>=0; i--) {

        while(!D.empty() && D.front() >= i+K)
            D.pop_front();
        while(!D.empty() && V[D.back()] >= V[i])
            D.pop_back();
        
        D.push_back(i);
        M[i] = D.front();
    }
    return M;
}

int main(){

    int N = 5;
    vl V = { 1, 4, 2, 3, 5 };

    vi M;
    M = nsv(N, V);
    assert(M[0] == -1 && M[2] == 0);

    M = swmin(N, V, 2);
    forall(i, 0, N) cout<<M[i]<<" ";
    cout<<"\n";

    assert(M[3] == 3 && M[1] == M[2]);
}