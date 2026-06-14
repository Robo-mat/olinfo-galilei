/*
XOR basis

Difficoltà: ****
Importanza: *

teoria:
 - https://codeforces.com/blog/entry/100066
 
problemi:
 - https://cses.fi/problemset/task/3191
 - https://cses.fi/problemset/task/3211
*/

#include <bits/stdc++.h>

using namespace std;

using ll = long long;

using vl = vector<ll>;

vl basis;

void add(ll x) { // magic algo
    for(auto i:basis)
        x = min(x, x^i);
    
    if(x != 0) basis.push_back(x);
}

ll maxxor() {
    ll x = 0;

    for(auto i:basis)
        x = max(x, x^i);

    return x;
}

ll nxor() {
    return 1ll << (basis.size());
}

int main() {

    vl v = { 5, 9, 10, 13, 1, 6 };

    for(auto x:v)
        add(x);
    
    assert(basis.size() == 4);
    assert(maxxor() == 15);
    assert(nxor() == 16);
}
