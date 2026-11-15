/*
Inversione di moebius

Difficoltà: ****
Importanza: *

Teoria:
 - https://codeforces.com/blog/entry/53925
 - https://nafis277.github.io/Notes/NTFunctions.pdf

Problemi:
 - https://cses.fi/problemset/task/2417

*/

#include <bits/stdc++.h>

using namespace std;

using ll = long long;

using vi = vector<int>;
using vl = vector<ll>;

constexpr int MAXVAL = 1e6 + 10;

int mob[MAXVAL];

void moebius() {
    fill(begin(mob), end(mob), 1);

    for(int i=2; i<MAXVAL; i++) {
        mob[i] = -mob[i];

        for(int j=2*i; j<MAXVAL; j+=i)
            mob[j] += mob[i];
    }
}

// esempio: https://cses.fi/problemset/task/2417
int main() {
    cin.tie(0);
    ios_base::sync_with_stdio(0);

    int N;
    cin>>N;

    vi A(N);
    for(int &a:A) cin>>a;

    moebius();

    vi F(MAXVAL);
    vl C(MAXVAL);

    for(auto &a:A)
        F[a]++;
    
    for(int i=1; i<MAXVAL; i++) {
        for(int j=i; j<MAXVAL; j+=i)
            C[i] += F[j];
    }

    ll ans = 0;

    for(int i=1; i<MAXVAL; i++)
        ans += mob[i] * C[i] * C[i];

    ans = (ans - F[1])/2;
    
    cout<<ans<<"\n";
}