#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using ll = long long;
using vl = vector<ll>;


struct segment {
    int N;
    vector<ll> T;

    segment() {};
    segment(int N, const vl &V){
        init(N, V);
    }

    void init(int N, const vl &V) {
        this->N = N;
        T.resize(2*N);

        forall(i, 0, N)
            T[N+i] = V[i];
        
        for(int i=N-1; i>=0; i--)
            T[i] = T[2*i] + T[2*i+1];
    }

    void upd(int i, ll val){
        i += N;
        T[i] = val;
        for(; i>1; i/=2)
            T[i/2] = T[i] + T[i^1];
    }

    ll query(int l, int r){
        ll res = 0;
        l += N, r += N;
        for (; l < r; l/=2, r/=2) {
            if(l%2) res += T[l++];
            if(r%2) res += T[--r];
        }
        return res;
    }

    ll query(int i){
        return T[i+N];
    }
};

int main(){

    int N = 5;
    vl V = {1,2,3,4,5};

    segment S(N, V);

    assert(S.query(1, 5) == 2+3+4+5);

    S.upd(2, 4);
    assert(S.query(2) == 4 && S.query(0, 3) == 1+2+4);
}