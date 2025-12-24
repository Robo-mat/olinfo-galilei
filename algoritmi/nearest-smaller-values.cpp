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

vi minK(int N, const vl &V, int K){ // minK[i] = indice del minimo in v[i-K+1 : i]

    vi M(N);
    deque<int> D;

    forall(i, 0, N){

        while(!D.empty() && D.front() < i-K+1)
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
    vl V = { 1, 2, 3, 4, 5 };

    vi M;
    M = nsv(N, V);
    assert(M[0] == -1 && M[2] == 1);

    M = minK(N, V, 2);
    assert(M[0] == M[1] && M[2] == 1);
}