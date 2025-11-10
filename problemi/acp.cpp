#include <bits/stdc++.h>

#define debug(...) //prinln(cerr, __VA_ARGS__)

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using ll = long long;
using vl=vector<ll>;

const int MOD = 1e9 + 7;

struct node {
    ll sum=0, val1=0, val2=0, len=0;
    array<ll, 2> lazy = {-1, 0};

    node() {}
    node(ll n) {
        upd(n);
    }

    void upd(ll n) {
        len = 1;
        sum = n;
        val1 = n;
        val2 = MOD-n;
    }

    void upd(node &l, node &r) {
        sum = (l.sum + r.sum) % MOD;
        len = l.len + r.len;
        val1 = ((l.val1 + (len * r.sum % MOD)) % MOD + r.val1) % MOD;
        val2 = ((l.val2 + r.val2) % MOD + (l.len * ((2* r.val1) % MOD + ((l.len-2)*r.sum % MOD) % MOD) % MOD)) % MOD;
    }

    void lazyupd() {
        ll val = lazy[1];
        sum = (val * len) % MOD;

        val1 = val * (len * (len+1) / 2) % MOD;
        val2 = (val * ((len-1)*(len)*(2*len-1) / 6) % MOD - (val*len)%MOD + MOD) % MOD;

        lazy = {-1, 0};
    }
};

struct segment {
    int N, N2;
    ll t=0;
    vector<node> T;

    segment(int n, const vl &A){
        N = n;
        for(N2=1; N2<N; N2*=2);

        T.resize(2*N2);

        forall(i, 0, N)
            T[i+N2].upd(A[i]);
        
        for(int i=N2-1; i>0; i--)
            T[i].upd(T[2*i], T[2*i+1]);
    }

    void push(int i){
        if(T[i].lazy[0] == -1) return;

        if(i >= N2){
            T[i].upd(T[i].lazy[1]);
        } else {
            T[2*i].lazy = max(T[i].lazy, T[2*i].lazy);
            T[2*i+1].lazy = max(T[i].lazy, T[2*i].lazy);
        }

        T[i].lazyupd();
    }

    void upd(int i, int tl, int tr, int l, int r, ll val) {

        if(l>tr || r<tl) return;
        if(l<=tl && tr<=r){
            if(tl==tr)
                T[i].upd(val);
            else
                T[i].lazy = {t, val};
            return;
        }

        push(i);

        int tm = (tl+tr)/2;

        upd(2*i, tl, tm, l, r, val);
        upd(2*i+1, tm+1, tr, l, r, val);

        T[i].upd(T[2*i], T[2*i+1]);
    }

    void upd(int l, int r, ll val){
        upd(1, 0, N2-1, l, r, val);
        t++;
    }

    node query(int i, int tl, int tr, int l, int r) {

        push(i);

        if(l>tr || r<tl) return node();
        if(l<=tl && tr<=r) return T[i];

        int tm = (tl+tr)/2;

        node n1 = query(2*i, tl, tm, l, r);
        node n2 = query(2*i+1, tm+1, tr, l, r);
        n1.upd(n1, n2);
        return n1;
    }

    ll query(int l, int r) {
        node n = query(1, 0, N2-1, l, r);
        return ((((ll)(l-r+1) * n.val1) % MOD - n.val2) % MOD + MOD) % MOD;
    }
};

int main() {
    // uncomment the two following lines if you want to read/write from files
    // ifstream cin("input.txt");
    // ofstream cout("output.txt");

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, Q;
    cin >> N >> Q;

    vl A(N);
    for (int i = 0; i < N; ++i)
        cin >> A[i];
    
    segment S(N, A);

    for (int i = 0; i < Q; ++i) {
        int type;
        cin >> type;
        if (type == 1) {
            int l, r;
            ll val;
            cin >> l >> r >> val;
            
            S.upd(l, r, val*(val+1) / 2);

        } else {
            int l, r;
            cin >> l >> r;
            
            cout << S.query(l, r) << "\n";
        }
    }

    return 0;
}