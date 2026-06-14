#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using pt = complex<ll>;
using rect = array<pt, 2>;

#define x real()
#define y imag()

const ll LLINF = LLONG_MAX;

bool cmpX(const pt &p1, const pt &p2){
    return p1.x<p2.x;
}

bool cmpY(const pt &p1, const pt &p2){
    return p1.y<p2.y;
}

ll dist(const pt &p1, const pt &p2){
    pt p3 = p2-p1;
    return p3.x*p3.x + p3.y*p3.y;
}

void merge_rect(rect &R1, const rect &R2) {
    R1[0] = {min(R1[0].x, R2[0].x), min(R1[0].y, R2[0].y)}; // min y
    R1[1] = {max(R1[1].x, R2[1].x), max(R1[1].y, R2[1].y)}; // max y
}

ll rectdist(const rect &r, const pt &p){
    ll dx = max(0ll, max(r[0].x-p.x, p.x-r[1].x));
    ll dy = max(0ll, max(r[0].y-p.y, p.y-r[1].y));
    return dx*dx + dy*dy;
}

struct node {
    int lnode = -1, rnode = -1, d;
    rect R;
};

struct kdtree {
    int N;
    vector<pt> &P;
    vector<node> nd;
    int root;

    kdtree(int N, vector<pt> &P): N(N), P(P){
        nd.resize(N);
        root = build(0, N, 0);
    }

    int build(int l, int r, int d){
        
        if(r == l) return -1;

        int m = (r+l)/2;
        
        nth_element(P.begin()+l, P.begin()+m, P.begin()+r, d%2? cmpX:cmpY);
        
        nd[m].d = d;
        nd[m].lnode = build(l, m, d+1);
        nd[m].rnode = build(m+1, r, d+1);

        nd[m].R[0] = nd[m].R[1] = P[m];
        if(nd[m].lnode != -1)
            merge_rect(nd[m].R, nd[nd[m].lnode].R);
        
        if(nd[m].rnode != -1)
            merge_rect(nd[m].R, nd[nd[m].rnode].R);
        
        return m;
    }

    void nneighbour(const pt &p, int s, ll &bestd, int &bestp){
        if(s == -1) return;
        node &n = nd[s];
        //cerr<<"cmp "<<P[s]<<"\t "<<n.d<<"\n";
        
        if(p!=P[s]){
            ll D = dist(P[s], p);
            if(D < bestd)
                bestd = D, bestp = s;
        }

        if((n.d%2? cmpX:cmpY)(p, P[s])){ // cmp X
            nneighbour(p, n.lnode, bestd, bestp);
            if((n.rnode !=-1) && rectdist(nd[n.rnode].R, p) < bestd)
                nneighbour(p, n.rnode, bestd, bestp);
        } else {
            nneighbour(p, n.rnode, bestd, bestp);
            if((n.lnode !=-1) && rectdist(nd[n.lnode].R, p) < bestd)
                nneighbour(p, n.lnode, bestd, bestp);
        }
    }

    pt nneighbour(const pt &p){
        ll res = LLINF;
        int idx = -1;
        nneighbour(p, N/2, res, idx);
        return P[idx];
    }
};

int main(){
    vector<pt> P = {{2,5}, {6,2}, {3,0}, {6,7}, {2,1}, {1,4}, {3,3}};
    kdtree kdt(P.size(), P);

    for(auto &p:P) cout<<p<<" ";
    cout<<"\n";
    
    cout<<kdt.nneighbour({6,4});
}