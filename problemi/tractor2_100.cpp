#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using ll = long long;

using vi = vector<int>;
using vl = vector<ll>;

using aii = array<int, 2>;
using all = array<ll, 2>;

constexpr ll inf = 1e17;

int main() {
    // uncomment the two following lines if you want to read/write from files
    // ifstream cin("input.txt");
    // ofstream cout("output.txt");

    cin.tie(0);
    ios_base::sync_with_stdio(0);

    ll N, M, K, L, U, V;
    cin >> N >> M >> K >> L >> U >> V;

    vector<int> X(M);
    for (int i = 0; i < M; ++i)
        cin >> X[i];

    vector<int> Y(M);
    for (int i = 0; i < M; ++i)
        cin >> Y[i];

    vector<ll> Z(M);
    for (int i = 0; i < M; ++i)
        cin >> Z[i];

    vector<ll> T(K);
    for (int i = 0; i < K; ++i)
        cin >> T[i];

    vector<int> P(L);
    for (int i = 0; i < L; ++i)
        cin >> P[i];

    // INSERT YOUR CODE HERE

    unordered_map<ll, ll> Mp;
    unordered_map<ll, int> E;

    vector<vector<all>> G(N);
    forall(i, 0, M) {
        G[X[i]].push_back({Y[i], Z[i]});
        G[Y[i]].push_back({X[i], Z[i]});
        E[X[i]*N+Y[i]] = i;
        E[Y[i]*N+X[i]] = i;
    }

    sort(T.begin(), T.end());

    ll sum = 0;

    forall(i, 0, L-1) {
        Mp[P[i]*N+P[i+1]] = sum;
        sum += V*Z[E[P[i]*N+P[i+1]]];
    }


    vl D(N, inf);

    priority_queue<all> pq;

    pq.push({0, 0});
    D[0] = 0;

    while(!pq.empty()) {
        auto [d, v] = pq.top();
        pq.pop();

        d *= -1;

        if(d != D[v]) continue;

        for(auto [c, w]:G[v]) {
            
            if(D[c] <= D[v] + w*U) continue;

            if(Mp.count(v*N+c)) {
                ll t0 = d - Mp[v*N+c];
                auto it = lower_bound(T.begin(), T.end(), t0);

                if(it != T.begin()) {
                    w = max(w*U, (*prev(it)) + Mp[v*N+c] + w*V - d);
                } else {
                    w *= U;
                }
            } else {
                w *= U;
            }

            if(D[c] > D[v] + w) {
                D[c] = D[v] + w;
                pq.push({-D[c], c});
            }
        }
    }

    cout << D[N-1] << endl;
}
