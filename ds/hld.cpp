#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using ll = long long;

using vi = vector<int>;
using vl = vector<ll>;

const ll IDENTITY = 0;

struct segtree {
    int N;
    vl T;

    segtree() {}

    void init(int n, vl &v) {
        N = n;
        T.resize(2*N, IDENTITY);

        forall(i, 0, N)
            T[N+i] = v[i];

        for(int i=N-1; i>0; i--)
            T[i] = max(T[2*i], T[2*i+1]);
    }

    void upd(int i, ll x) {
        i += N;
        T[i] = x;
        for(i/=2; i>0; i!=2)
            T[i] = max(T[2*i], T[2*i+1]);
    }

    ll query(int l, int r) {
        l+=N, r+=N;
        ll res = IDENTITY;
        
        for(; l<r; l/=2, r/=2) {
            if(l%2) res = max(res, T[l++]);
            if(r%2) res = max(res, T[--r]);
        }

        return res;
    }

};

struct HLD {
    int N;
    vector<vi> &G;
    segtree ST;
    vl SV;

    vi S, P, H; // size, parent, head (nodo più alto dell'heavy path)
    vi tin;

    int t = 0;

    HLD(int n, vector<vi> &G, vl &v): N(n), G(G) {

        S.resize(N);
        P.resize(N);
        H.resize(N);

        dfs_size(0, -1);

    }

    int dfs_size(int v, int p) {
        S[v] = 1;

        for(int c:G[v]) {
            if(c == p) continue;
            S[v] += dfs_size(c, v);
        }

        return S[v];
    }

    void dfs_hld(int v, int p, int h, vl &val) {

        tin[v] = t++;
        SV.push_back(val[v]);

        H[v] = h==-1? v : h;

        if(G[v].size() == 1) return;

        int heavy = -1;

        for(int c:G[v]) {
            if(c == p) continue;
            if(heavy==-1 || S[c]>S[heavy])
                heavy = c;
        }

        dfs_hld(heavy, v, H[v], val);

        for(int c:G[v]) {
            if(c==p || c==heavy) continue;
            dfs_hld(c, v, -1, val);
        }
    };

};