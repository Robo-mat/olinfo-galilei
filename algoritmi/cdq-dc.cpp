/*
Esempio di applicazione di CDQ divide&conquer

Difficoltà: ****
Importanza: **

Teoria:
 - https://codeforces.com/blog/entry/150934
 - https://robert1003.github.io/2020/01/31/cdq-divide-and-conquer.html

Problemi:
 - https://oj.uz/problem/view/JOI19_examination (implementato qui sotto)
 - Vedi i link di teoria
*/


#include <bits/stdc++.h>

using namespace std;

#define forall(i, s, e) for(int i=(s); i<(e); i++) //NOLINT

#define ssize(x) (int)(x).size()

#define make_unique(x) (x).erase(unique(begin(x), end(x)), end(x))

#define group forward_as_tuple

namespace rg = ranges;
namespace vs = views;

using ll = long long;

using vi = vector<int>;

using pt = array<int, 4>;

struct fenwick {
    int N;
    vi T;

    fenwick(int n) {
        N = n;
        T.resize(N+1);
    }

    void add(int i, int x) {
        if(x == 0) return;
        i++;
        while(i <= N) {
            T[i] += x;
            i += i & (-i);
        }
    }

    int sum(int r) { // [0, r)
        int res = 0;
        while(r > 0) {
            res += T[r];
            r -= r & (-r);
        }
        return res;
    }
};

struct idxcomp {
    vi x;

    idxcomp() {}
    idxcomp(vi &v) {
        x.resize(ssize(v));
        rg::copy(v, x.begin());
        run();
    }

    void run() {
        rg::sort(x);
        auto r = rg::unique(x);
        x.erase(r.begin(), r.end());
    }

    void add(int y) {
        x.push_back(y);
    }

    int reduce(int y) {
        return rg::lower_bound(x, y) - x.begin();
    }

    int size() {
        return ssize(x);
    }
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int N, Q;
    cin>>N>>Q;

    int M = N+Q;

    vector<pt> P(M);

    int a, b, c;
    idxcomp A, B, C;

    forall(i, 0, N) {
        cin>>a>>b;
        c = a+b;
        P[i] = {a, b, c, i};
        A.add(a), B.add(b), C.add(c);
    }

    forall(i, N, M) {
        cin>>a>>b>>c;
        P[i] = {a, b, c, i};
    }

    A.run();
    B.run();
    C.run();

    forall(i, 0, M) {
        P[i] = {
            ssize(A)-1-A.reduce(P[i][0]),
            ssize(B)-1-B.reduce(P[i][1]),
            ssize(C)-1-C.reduce(P[i][2]),
            i,
        };
    }

    rg::sort(P, [&](auto &a, auto &b) { return group(a[2], a[3]) < group(b[2], b[3]); });

    vi ans(M);

    fenwick F(M);

    auto solve2D = [&](int l, int r) {
        const auto &sub = P | vs::take(r) | vs::drop(l);

        int m = (l+r)/2;

        vi I(ssize(sub));
        iota(I.begin(), I.end(), 0);

        rg::sort(I, [&](int a, int b){ return group(sub[a][1], sub[a][3]) < group(sub[b][1], sub[b][3]); });

        for(int i:I) {
            if(i+l >= m) ans[sub[i][3]] += F.sum(sub[i][0]+1);
            else F.add(sub[i][0], (sub[i][3]<N));
        }

        for(int i:I)
            if(i+l < m) F.add(sub[i][0], -(sub[i][3]<N));
    };

    function<void(int, int)> solve3D = [&](int l, int r) {
        if(r - l < 2) return;

        int m = (l + r)/2;

        solve3D(l, m);
        solve3D(m, r);

        solve2D(l, r);
    };

    solve3D(0, M);

    forall(i, N, M) {
        cout<<ans[i]<<"\n";
    }
}
