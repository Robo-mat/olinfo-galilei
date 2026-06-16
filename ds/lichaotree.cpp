/*
Li Chao Tree per CHT generico

Difficoltà: ****
Importanza: ***

teoria:
 - https://cp-algorithms.com/geometry/convex_hull_trick.html#li-chao-tree

problemi:
 - https://cses.fi/problemset/task/2085
 - https://training.olinfo.it/task/ois_boring
*/

#include <bits/stdc++.h>

using namespace std;

using ll = long long;

constexpr ll inf = 1e16;

struct line {
    ll m, q;

    line(): m(0), q(inf) {}
    line(ll m, ll q): m(m), q(q) {}

    ll operator()(ll x) {
        return m*x+q;
    }
};

struct LCT {
    
    struct node {
        line fun;
        int l=-1, r=-1;
    };

    vector<node> T;
    ll lb, ub;

    LCT(ll lb, ll ub): lb(lb) { // [lb, ub]
        ll n;
        for(n=1; n<(ub+1-lb); n*=2);

        this->ub = lb+n-1;

        T.emplace_back();
    }

    void extend(int i) {
        if(T[i].l == -1) {
            T[i].l = T.size();
            T.emplace_back();
        }

        if(T[i].r == -1) {
            T[i].r = T.size();
            T.emplace_back();
        }
    }

    void insert(int i, ll tl, ll tr, line &fn) {

        auto &fi = T[i].fun;

        ll tm = (tl+tr)/2;

        if(fn(tm) < fi(tm)) swap(fi, fn);
        
        if(tl == tr) return;

        extend(i);

        if(fn(tl) < fi(tl))
            insert(T[i].l, tl, tm, fn);
        else
            insert(T[i].r, tm+1, tr, fn);
    }

    void insert(ll m, ll q) {
        line l{m, q};
        insert(0, lb, ub, l);
    }

    ll query(int i, ll tl, ll tr, ll x) {
        if(tl == tr) return T[i].fun(x);

        extend(i);

        ll tm = (tl+tr)/2;

        if(x <= tm)
            return min(T[i].fun(x), query(T[i].l, tl, tm, x));
        else
            return min(T[i].fun(x), query(T[i].r, tm+1, tr, x));
    }

    ll query(ll x) {
        return query(0, lb, ub, x);
    }
};

int main() {
 
    int N;
    ll X;
 
    cin>>N>>X;
 
    vector<ll> S(N), F(N);
    vector<ll> DP(N);
 
    LCT lct(0, 1e13);
 
    for(auto &s:S) cin>>s;
    for(auto &f:F) cin>>f;
 
    lct.insert(X, 0);
 
    for(int i=0; i<N; i++) {
        DP[i] = lct.query(S[i]);
        lct.insert(F[i], DP[i]);
    }
 
    cout<<DP[N-1]<<"\n";
}