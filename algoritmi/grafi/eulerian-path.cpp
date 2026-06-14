/*
Cammini e cicli euleriani (percorsi che passano per ogni arco di un arfo non diretto esattamente una volta)

Difficoltà: ***
Importanza: **

teoria:
 - pdf di Carlin, pag. 40
 - https://training.olinfo.it/cph.pdf#page=183

problemi:
 - https://cses.fi/problemset/task/1693
 - https://training.olinfo.it/task/oii_matita
 - (non credo ci sia molto più dell'implementazione diretta)
*/

#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using vi = vector<int>;
using vb = vector<bool>;


vector<multiset<int>> G; // !! MULTISET !!
int N, M;

bool eulerian_path(vi &p, int s = -1) { // testato anche col problema matita

    if(M == 0) return 1;

    int a=-1, b=-1;
    int m = M;

    bool force_start = (s!=-1);

    forall(i, 0, N) {
        if(G[i].size() % 2 == 0) {
            if(s == -1 && G[i].size()!=0)
                s = i;
        }
        else if(a == -1) a=i;
        else if(b == -1) b=i;
        else return 0;
    }

    if(a != -1){
        if(b==-1) return 0;
        G[a].insert(b);
        G[b].insert(a);
        
        if(force_start){
            if(s!=a && s!=b) return 0;
        } else s = a;
        
        m++;
    }

    auto visit = [&](auto visit, int i) -> void {
        while(!G[i].empty()) {
            int c = *G[i].begin();
            G[i].erase(G[i].begin());
            G[c].erase(G[c].find(i)); // NON solo erase(i)
            visit(visit, c);
        }

        p.push_back(i);
    };

    visit(visit, s);

    if(p.size() != m+1) return 0;

    if(a == -1) return 1; // ciclo euleriano

    int x = -1;
    forall(i, 1, p.size()) {
        if((p[i] == a && p[i-1] == b) || (p[i] == b && p[i-1] == a)){
            x = i;
            break;
        }
    }

    vi tmp(p.size()-1);
    int tmpi = 0;

    forall(i, x, p.size())
        tmp[tmpi++] = p[i];
    forall(i, 1, x)
        tmp[tmpi++] = p[i];
    p = tmp;

    if(force_start && s != p[0])
        reverse(p.begin(), p.end());

    return 1;
}

int main() {

    G = {
        {},
        {2, 3},
        {1, 3},
        {1, 2, 4, 5, 6, 8},
        {3, 5},
        {3, 4},
        {3, 7},
        {6, 8},
        {3, 7},
        {},
    };

    N = 10;
    M = 10;

    vi p;
    bool b = eulerian_path(p, 3);

    assert(b);
    assert(p.size() == M+1);
    println("{}", p);
}
