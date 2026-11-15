/*
Connettività dinamica: risponde a query di aggiunte/rimozioni di archi offline

Difficoltà: ****
Importanza: **

Teoria:
 - https://cp-algorithms.com/data_structures/deleting_in_log_n.html
 - https://wiki.olinfo.it/it/lezioni/advanced/connettivita-dinamica

Problemi:
 - https://cses.fi/problemset/task/2133
 - https://training.olinfo.it/task/ois_andqueries
*/

#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using vi = vector<int>;

using aii = array<int, 2>;

aii &srt(aii &x) { // sort di un aii
    if(x[0]>x[1]) swap(x[1], x[0]);
    return x;
}

struct RDSU {
    struct edit {
        int a, b, pa, pb;
        int c;
        edit(int a, int b, int ra, int rb, int c): a(a), b(b), pa(ra), pb(rb), c(c) {}
    };

    int N, C;
    stack<edit> E;
    vector<int> P;

    void init(int n) {
        N = C = n;
        P.assign(N, -1);
    }

    int find(int i) {
        return P[i]<0? i : find(P[i]);
    }

    bool merge(int a, int b) {
        a = find(a);
        b = find(b);

        if(a == b) {
            E.emplace(-1,-1,-1,-1,-1);
            return 0;
        }

        E.emplace(a, b, P[a], P[b], C);

        if(P[a] > P[b]) swap(a, b);
        
        P[a] += P[b];
        P[b] = a;
        C--;

        return 1;
    }

    void rollback() {
        if(E.empty()) return;
        auto [a, b, pa, pb,c] = E.top();
        E.pop();

        if(a == -1) return;
        
        P[a] = pa, P[b] = pb;
        C = c;
    }
};

struct dyconn {
    int n;
    int q, Q;

    vector<vector<aii>> ST;
    RDSU dsu;

    vi ans;

    dyconn(int n, int q, vector<aii> &qrs, vector<aii> &start): n(n), q(q) {
        for(Q=1; Q<q; Q*=2);
        
        ST.resize(2*Q);
        
        ans.resize(q);
        dsu.init(n);

        map<aii, int> L;

        for(auto &x:start)
            L[srt(x)] = 0;

        forall(i, 0, q-1) {
            srt(qrs[i]);

            auto it = L.find(qrs[i]);

            if(it==L.end()) {
                L[qrs[i]] = i+1;

            } else {
                assign(it->second, i, qrs[i]);
                L.erase(it);
            }
        }

        for(auto &[x, l]:L)
            assign(l, Q-1, x);
        
        dfs(1);
    }

    void assign(int i, int tl, int tr, int l, int r, const aii &x) {
        if(tr<l || r<tl) return;
        if(l<=tl && tr<=r) {
            ST[i].push_back(x);
            return;
        }

        int tm = (tl+tr)/2;

        assign(2*i, tl, tm, l, r, x);
        assign(2*i+1, tm+1, tr, l, r, x);
    }

    void assign(int l, int r, const aii &x) {
        assign(1, 0, Q-1, l, r, x);
    }

    void dfs(int i) {
        for(auto &[a,b] : ST[i])
            dsu.merge(a, b);
        
        if(i >= Q) {
            if(i < Q+q) ans[i-Q] = dsu.C;
            //debug("query {} ans {}", i-Q, dsu.C);

        } else {
            dfs(2*i);
            dfs(2*i+1);
        }

        for(auto &x:ST[i]) //NOLINT
            dsu.rollback();
    }
};

// esempio: https://cses.fi/problemset/task/2133
int main() {
    cin.tie(0);
    ios_base::sync_with_stdio(0);
    
    int N, M, Q;
    cin>>N>>M>>Q;

    vector<aii> start, qrs;

    int u, v;

    forall(i, 0, M) {
        cin>>u>>v;
        u--, v--;
        start.push_back({u, v});
    }

    int t;

    forall(i, 0, Q) {
        cin>>t>>u>>v;
        u--, v--;
        qrs.push_back({u, v});
    }


    dyconn DCN(N, Q+1, qrs, start);

    auto &ans  = DCN.ans;

    for(int i=0; i<=Q; i++)
        cout<<ans[i]<<" ";
    cout<<"\n";
}