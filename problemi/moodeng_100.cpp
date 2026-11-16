#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using ll = long long;

using vi = vector<int>;
using vl = vector<ll>;

using aii = array<int, 2>;
using all = array<ll, 2>;

constexpr int inf = 1e9;
constexpr ll mod = 998244353;

struct segtree {
    int N;
    vi T;

    segtree(int n) {
        N = n;
        T.resize(2*N, inf);
    }

    void upd(int i, int x) {
        i += N;
        T[i] = x;
        for(i/=2; i>0; i/=2)
            T[i] = min(T[2*i], T[2*i+1]);
    }

    int query(int l, int r) {
        l += N, r += N;
        int res = inf;
        for(; l<r; l/=2, r/=2) {
            if(l%2) res = min(res, T[l++]);
            if(r%2) res = min(res, T[--r]);
        }
        return res;
    }
};

int main() {
    // uncomment the two following lines if you want to read/write from files
    // ifstream cin("input.txt");
    // ofstream cout("output.txt");

    int N;
    cin >> N;

    vector<int> B(N);
    for (int i = 0; i < N; ++i)
        cin >> B[i];

    vector<int> S(N);
    for (int i = 0; i < N; ++i)
        cin >> S[i];

    segtree st(N);

    st.upd(N-1, 0);

    for(int i=N-2; i>=0; i--) {

        int dp;
        
        if(S[i] != -1) {
            dp = st.T[S[i]+N];
        } else {
            dp = st.query(i, i+B[i]+1)+1;
        }

        st.upd(i, dp);
    }

    int ans = st.T[N];
    if(ans >= inf) ans = -1;

    cout << ans << endl;

    return 0;
}
