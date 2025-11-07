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
    node(int l, int r, ll val): l(l), r(r), val(val) {

    }

    void upd(const vector<node> &T){
        val = T[l].val + T[r].val;
    }
};

int log2(int n){
    return 31 - __builtin_clz(n);
}

struct psegment {
    int N, N2;
    vector<node> T;
    vi roots;

    psegment() {}
    psegment(int N, const vl &V){
        init(N, V);
    }

    void init(int N, const vl &V){
        roots.push_back(1);
        
        this->N = N;
        N2 = 1<<(log2(N)+1);

        T.resize(2*N2);

        for(int i=0; i<N; i++)
            T[i+N].val = V[i];
        
        for(int i=N-1; i>0; i--){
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

    ll query(int i, int tl, int tr, int l, int r){
        cout<<"query("<<i<<" "<<tl<<" "<<tr<<" "<<l<<" "<<r<<")\n";
        if(l>tr || r<tl) return IDENTITY;
        if(l<=tl && r>=tr) return T[i].val;
        
        int tm = (tl+tr)/2;
        return query(T[i].l, tl, tm, l, r) + query(T[i].r, tm+1, tr, l, r);
    }

    ll query(int version, int l, int r){
        return query(roots[version], 0, N2-1, l, r);
    }

    ll query(int l, int r){
        return query(roots.back(), 0, N2-1, l, r);
    }
};

int main(){

    int N = 5;    
    vl v = {1,2,3,4,5};

    psegment S(N, v);

    for(auto n:S.T){
        cout<<n.val<<" "<<n.l<<" "<<n.r<<"\n";
    }

    cout<<S.query(2,4)<<"\n";
    assert(S.query(1, 3) == 2+3+4);

    S.upd(2, 10);

    assert(S.query(1, 3) == 10+3+4);
    assert(S.query(0, 1, 3) == 2+3+4);
}