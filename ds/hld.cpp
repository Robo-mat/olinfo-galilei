/*
Heavy Light Decomposition

Difficoltà: ****
Importanza: **

teoria:
 - https://cp-algorithms.com/graph/hld.html

problemi:
 - https://cses.fi/problemset/task/2134/
*/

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
        for(i/=2; i>0; i/=2)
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

    ll query(int i) {
        return T[i+N];
    }

};

struct HLD {
    int N;
    vector<vi> &G;
    segtree ST;
    vl SV;

    vi S, P, H; // size, parent, head (nodo più alto dell'heavy path)
    vi tin, tout;

    int t = 0;

    HLD(int n, vector<vi> &G, vl &v): N(n), G(G) {

        S.resize(N);
        P.resize(N);
        H.resize(N);

        tin.resize(N);
        tout.resize(N);

        dfs_size(0, 0);
        dfs_hld(0, 0, v);

        ST.init(N, SV);
    }

    int dfs_size(int v, int p) {
        S[v] = 1;
        P[v] = p;

        for(int &c:G[v]) {
            if(c == p) continue;

            S[v] += dfs_size(c, v);

            if(S[c] > S[G[v][0]])
                swap(G[v][0], c);
        }

        return S[v];
    }

    void dfs_hld(int v, int p, vl &val) {

        tin[v] = t++;
        SV.push_back(val[v]);

        for(int c:G[v]) {
            if(c == p) continue;
            H[c] = c==G[v][0] ? H[v] : c;
            dfs_hld(c, v, val);
        }

        tout[v] = t;
    };

    bool anc(int u, int v) {
        return tin[u] <= tin[v] && tout[v] <= tout[u];
    }

    ll query(int a, int b) {
        ll res = IDENTITY;
        for(;; a = P[H[a]]) {
            if(tin[a] < tin[b]) swap(a, b);
            if(tin[H[a]] <= tin[b]) break;
            res = max(res, ST.query(tin[H[a]], tin[a]+1));
        }
        res = max(res, ST.query(tin[b], tin[a]+1));
        return res;
    }

    void upd(int v, ll x) {
        ST.upd(tin[v], x);
    }
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int N, Q;
    cin>>N>>Q;

    vector<vi> G(N);
    
    int u, v;
    ll x;

    vl V(N);

    forall(i, 0, N)
        cin>>V[i];

    forall(i, 1, N) {
        cin>>u>>v;
        u--, v--;
        G[u].push_back(v);
        G[v].push_back(u);
    }

    HLD hld(N, G, V);

    int ty;

    forall(q, 0, Q) {
        cin>>ty;

        if(ty == 1) {
            cin>>u>>x;
            u--;
            hld.upd(u, x);
        
        } else {
            cin>>u>>v;
            u--, v--;
            cout<<hld.query(u,v)<<" ";
        }
    }

    cout<<"\n";
}