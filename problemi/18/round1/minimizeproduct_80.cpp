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

ll modexp(ll b, ll e) {
    if(e == 0) return 1;
    ll res = modexp(b, e/2);
    res = (res * res)%mod;
    if(e%2) res = (res*b)%mod;
    return res;
}

ll inverse(ll x) {
    return modexp(x, mod-2);
}

const ll inv2 = inverse(2);

ll choose2(ll x) {
    return ((x * (x-1) % mod) * inv2)%mod;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, Q;
    cin >> N >> Q;

    vector<int> arr(N);
    for (int i = 0; i < N; ++i)
        cin >> arr[i];

    vector<int> l(Q), r(Q);
    vl k(Q);
    for (int i = 0; i < Q; ++i)
        cin >> l[i] >> r[i] >> k[i], r[i]++;

    vector<ll> ans(Q);

    vi S0(N+1), S1(N+1);
    forall(i, 0, N) {
        S0[i+1] = S0[i] + (arr[i] == 0);
        S1[i+1] = S1[i] + (arr[i] < 0);
    }

    forall(q, 0, Q) {
        if(k[q] == 0) {
            ans[q] = 1;
            continue;
        }
        
        ll x = r[q]-l[q];

        ll ans0;

        if((choose2(x+1) + mod -1)%mod == 0) {
            ans0 = k[q]+1;
        } else {
            ans0 = (modexp(choose2(x+1), k[q]+1)+mod-1) * inverse( (choose2(x+1) + mod -1)%mod ) % mod;
        }
        
        if(S0[r[q]] - S0[l[q]] > 0) {
            ans[q] = ans0;
            continue;
        }
        
        ll p = ( (x*(x+1)/2 - (x+1)/2)/2 ) % mod;
        ll d = (x*(x+1)/2 + mod - p) % mod;

        ll ans1;

        if((p-d+mod-1)%mod == 0) {
            ans1 = (inv2 * (ans0 + k[q])) % mod;
        } else {
            ans1 = (inv2 * (ans0 + ((modexp((p+mod-d)%mod, k[q]+1)+mod-1) * inverse((p + mod-d-1)%mod) % mod))) % mod;
        }

        bool b = (S1[r[q]] - S1[l[q]]) % 2;
        if(b) {
            ans[q] = ans1;
        } else {
            ans[q] = (ans0 + mod - ans1) % mod;
        }
    }

    for (int i = 0; i < Q; ++i)
        cout << ans[i] << "\n";

    return 0;
}
