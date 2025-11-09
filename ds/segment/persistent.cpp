#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using vi = vector<int>;
using vl = vector<ll>;

const ll IDENTITY = 0;

struct node {
    int l=-1, r=-1;
    ll val = IDENTITY;

    node() {}
    node(int l, int r, ll val): l(l), r(r), val(val) {}

    void upd(const vector<node> &T){
        val = T[l].val + T[r].val;
    }
};

struct psegment {
    int N, N2;
    vector<node> T;
    vi roots;

    psegment() {}
    psegment(int n, const vl &V){
        init(n, V);
    }

    void init(int n, const vl &V){
        roots.push_back(1);
        
        N = n;

        for(N2 = 1; N2<N; N2*=2);

        T.resize(2*N2);

        for(int i=0; i<N; i++)
            T[i+N2].val = V[i];
        
        for(int i=N2-1; i>0; i--){
            T[i].l = 2*i;
            T[i].r = 2*i+1;
            T[i].upd(T);
        }
    }

    int upd(int i, int tl, int tr, int p, ll val){
        if(tl == tr){
            T.emplace_back(-1, -1, val);
            return T.size()-1;
        }

        int tm = (tl+tr)/2;
        
        int nl=T[i].l, nr=T[i].r; // new l, new r

        if(p<=tm)
            nl = upd(T[i].l, tl, tm, p, val);
        else
            nr = upd(T[i].r, tm+1, tr, p, val);
        
        T.emplace_back(nl, nr, 0LL);
        T.back().upd(T);
        return T.size()-1;
    }

    void upd(int p, ll val){
        int root = upd(roots.back(), 0, N2-1, p, val);
        roots.push_back(root);
    }

    ll query(int i, int tl, int tr, int l, int r){ // [l, r]
        if(l>tr || r<tl) return IDENTITY;
        if(l<=tl && tr<=r) return T[i].val;
        
        int tm = (tl+tr)/2;
        return query(T[i].l, tl, tm, l, r) + query(T[i].r, tm+1, tr, l, r);
    }

    ll query(int version, int l, int r){ // [l, r)
        return query(roots[version], 0, N2-1, l, r-1);
    }

    ll query(int l, int r){ // [l, r)
        return query(roots.back(), 0, N2-1, l, r-1);
    }

    vl getvec(int version){
        vl v(N);
        int n=0;

        stack<int> S;
        S.push(roots[version]);
        while(n<N){
            int i = S.top();
            S.pop();

            if(T[i].l==-1){
                v[n++] = T[i].val;
            } else {
                S.push(T[i].r);
                S.push(T[i].l);
            }
        }
        return v;
    }

    vl getvec(){
        return getvec(roots.size()-1);
    }
};

int main(){

    int N = 5;    
    vl v = {1,2,3,4,5};

    psegment S(N, v);

    assert(S.query(1, 4) == 2+3+4);

    S.upd(1, 10);
    S.upd(4, 0);

    assert(S.query(1, 4) == 10+3+4);
    assert(S.query(0, 0, 2) == 1+2);

    vl true_vec = {1,10,3,4,5};
    assert(S.getvec(1) == true_vec);
}