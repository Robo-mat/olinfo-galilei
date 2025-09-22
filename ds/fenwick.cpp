#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;
using ll = long long;

using vl=vector<ll>;

struct fenwick {
    int N;
    vl T;

    fenwick(){}
    fenwick(int N, const vl &V){
        init(N, V);
    }

    void init(int N, const vl &V){
        this->N = N;
        T.resize(N+1);
        forall(i, 0, N) // questa e' O(NlogN); si puo' fare in O(N) calcolandosi le somme prefisse di V
            add(i+1, V[i]);
    }

    ll sum(int i){ // 1-based
        ll s = 0;
        while(i>0){
            s += T[i];
            i -= i&(-i);
        }
        return s;
    }

    ll sum(int l, int r){ // 1-based
        return sum(r-1) - sum(l-1);
    }

    void add(int i, ll val){ // 1-based
        while(i <= N){
            T[i] += val;
            i += i&(-i);
        }
    }
};

int main(){

    int N = 5;
    vl v = {1,2,3,4,5};

    fenwick F(N, v);
    assert(F.sum(3) == 1+2+3);
    assert(F.sum(2, 5) == 2+3+4);

    F.add(5, 4);
    assert(F.sum(1, 6) == 1+2+3+4+9);
}