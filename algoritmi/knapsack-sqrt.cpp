/*
Knapsack in O(w√w) (w è la somma dei pesi)

Difficoltà: ****
Importanza: **

teoria:
 - https://training.olinfo.it/cph.pdf#page=264

problemi:
 - https://cses.fi/problemset/task/1706
 - https://cses.fi/problemset/task/1159
*/

#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using vi = vector<int>;

using ll = long long;

constexpr int MAXN = 1e5+10;
constexpr int MAXW = 1e5 + 10;

bitset<MAXW> knapsack(vi &w) {

    forall(k, 1, MAXW) {
        for(int i=2; w[k]>i; i*=2) {
            w[k] -= i;
            w[i*k]++;
        }
    }

    bitset<MAXW> DP;
    DP[0] = 1;

    for(int k=1; k<MAXW;) {
        if(w[k]==0) {
            k++;
            continue;
        }
        
        DP |= DP<<k;

        w[k]--;
    }

    return DP;
}
