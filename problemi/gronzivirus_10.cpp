#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using ll = long long;

using vi = vector<int>;
using vl = vector<ll>;

using aii = array<int, 2>;
using all = array<ll, 2>;

constexpr ll inf = 1e17;
constexpr ll mod = 998244353;

int main() {
    // uncomment the two following lines if you want to read/write from files
    // ifstream cin("input.txt");
    // ofstream cout("output.txt");

    int N, M, Q;
    cin >> N >> M >> Q;

    vector<int> A(M), B(M), C(M);
    for (int i = 0; i < M; ++i)
        cin >> A[i] >> B[i] >> C[i];

    // event i: T[i] = 1 -> X[i], K[i], V[i];  T[i] = 2 -> L[i], R[i]
    vector<int> T(Q), X(Q), K(Q), H(Q), L(Q), R(Q);
    for (int i = 0; i < Q; ++i) {
        cin >> T[i];
        if (T[i] == 1)
            cin >> X[i] >> K[i] >> H[i];
        else
            cin >> L[i] >> R[i];
    }

    vector<vector<all>> G(N);

    forall(i, 0, M) {
        G[A[i]].push_back({B[i], C[i]});
        G[B[i]].push_back({A[i], C[i]});
    }

    vi V(N);

    vl HH(N);
    
    auto dfs = [&](auto dfs, int v, ll h, ll k) -> void {
        if(V[v]) return;
        V[v] = 1;

        HH[v] += h;

        for(auto [c, w]:G[v]) {
            if(w > k) continue;
            dfs(dfs, c, h, k);
        }
    };

    // INSERT YOUR CODE HERE


    for (int i = 0; i < Q; ++i)
        if (T[i] == 1) {
            V.assign(N, 0);
            dfs(dfs, X[i], H[i], K[i]);
        } else {
            ll res = inf;
            forall(j, L[i], R[i]+1) {
                res = min(res, HH[j]);
            }
            cout<<res<<"\n";
        }

    return 0;
}
