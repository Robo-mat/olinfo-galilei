#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using vi = vector<int>;

using ll = long long;
using pt = array<ll, 2>;

#define uset unordered_set
#define umap unordered_map

pt operator+(pt a, pt b) { return {a[0]+b[0], a[1]+b[1]}; };
pt operator-(pt a, pt b) { return {a[0]-b[0], a[1]-b[1]}; };
pt operator+=(pt &a, pt b) { return a=a+b; };
pt operator-=(pt &a, pt b) { return a=a-b; };


int main() {

    int S;
    cin>>S;

    ll X, Y;

    set<pt> Pn;
    vector<array<pt, 2>> Ss;
    set<array<pt, 2>> Sn;
    
    pt p1s, p2s;

    forall(i, 0, S) {

        cin>>X>>Y;
        p1s = {X, Y};

        cin>>X>>Y;
        p2s = {X, Y};

        Ss.push_back({p1s, p2s});
    }

    int N;
    cin>>N;

    pt p1n, p2n;

    forall(i, 0, N) {

        cin>>X>>Y;
        p1n = {X, Y};

        cin>>X>>Y;
        p2n = {X, Y};

        Pn.insert(p1n);
        Pn.insert(p2n);
        Sn.insert({p1n, p2n});
    }

    int ans = 0;

    for(auto &p:Pn) {

        pt d = p-p1s;

        bool ok = 1;

        for(auto &[p1, p2]:Ss) {
            if(!Sn.count({p1+d, p2+d}) && !Sn.count({p2+d, p1+d})) {
                ok=0;
                break;
            }
        }

        ans += ok;
    }

    cout<<ans<<"\n";
}