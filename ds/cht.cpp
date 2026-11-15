/*
CHT per rette con coefficiente angolare crescente/decrescente

Difficoltà: ****
Importanza: **

Teoria:
 - Questa versione non so dove trovarla!!!

Problemi:
 - https://cses.fi/problemset/task/2084
*/

#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using ft = double;

using vl = vector<ll>;

constexpr ll inf = 1e9; // non troppo grande

struct line {
    ll m, q;

    line(ll M, ll Q): m(M), q(Q) {}

    ll operator()(ll x) const {
        return m*x+q;
    }
};

ll xintersect(const line &l1, const line &l2) {
    auto [m1, q1] = l1;
    auto [m2, q2] = l2;

    if(m1 == m2) return -inf;

    return ceil((ft)(q2-q1) / (m1-m2));
}

struct CHT { // find min => m decrescenti
    vl P;
    vector<line> L;

    bool insert(const line &a) {

        while(!L.empty()) {
            line &b = L.back();
            ll p = P.back();

            if(a.m == b.m && a.q >= b.q)
                return 0;

            if(a(p) > b(p)) break;

            L.pop_back();
            P.pop_back();
        }

        if(!L.empty())
            P.push_back(xintersect(a, L.back()));
        else
            P.push_back(-inf);
        
        L.push_back(a);
        return 1;
    }

    void clear() {
        P.clear();
        L.clear();
    }

    ll query(ll x) {
        assert(!P.empty());
        int i = upper_bound(P.begin(), P.end(), x) - P.begin() - 1;
        return L[i](x);
    }
};

int main() {
    int N;
    ll X;
 
    cin>>N>>X;
 
    vector<ll> S(N), F(N);
    vector<ll> DP(N);
 
    CHT cht;
 
    for(auto &s:S) cin>>s;
    for(auto &f:F) cin>>f;
 
    cht.insert(line(X, 0));
 
    for(int i=0; i<N; i++) {
        DP[i] = cht.query(S[i]);
        cht.insert(line(F[i], DP[i]));
    }
 
    cout<<DP[N-1]<<"\n";
}
