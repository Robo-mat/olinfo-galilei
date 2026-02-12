#include <bits/stdc++.h>

using namespace std;

#define uset unordered_set
#define umap unordered_map

int main() {

    cin.tie(0);
    ios_base::sync_with_stdio(0);

    int N;
    cin>>N;

    map<int, set<int>> M;

    map<int, array<int, 3>> C;
    
    int id;
    for(int i=0; i<N; i++) {
        cin>>id;
        auto &c = C[id];
        cin>>c[0]>>c[1]>>c[2];

        if(c[0] != -1) M[c[0]].insert(id);
        if(c[1] != -1) M[c[1]].insert(id);
        if(c[2] != -1) M[c[2]].insert(id);
    }

    int ans = 0;
    
    for(auto &[id, c]:C) {
        if(c[0] != -1 && M[id].count(c[0])) ans++;
        if(c[1] != -1 && M[id].count(c[1])) ans++;
        if(c[2] != -1 && M[id].count(c[2])) ans++;
    }

    cout<<ans/2<<"\n";

}
