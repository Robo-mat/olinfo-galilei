/*
Calcolo di una successione per ricorrenza usando l'esponenziazione di matrici

Difficoltà: ***
Importanza: **

Teoria:
 - https://training.olinfo.it/cph.pdf#page=230

Problemi:
 - https://training.olinfo.it/task/abc_progetti
 - https://training.olinfo.it/task/ois_dishonestpaths
*/

#include <bits/stdc++.h>

using namespace std;

using ll = long long;

using mat = array<ll, 4>;

const ll MOD = 1e9 + 7;

mat base = {0, 1, 1, 1};
mat id   = {1, 0, 0, 1};

/*
indici:
{0,1,2,3}
   =
  0 1
  2 3

base =
 0 1
 1 1


in generale:
0 1 0 ... 0
0 0 1 ... 0
...
0 0 0 ... 1
a b c ... z


id = 
 1 0
 0 1
*/


mat matmul(mat m1, mat m2){
    return {
        (m1[0]*m2[0] + m1[1]*m2[2])%MOD,
        (m1[0]*m2[1] + m1[1]*m2[3])%MOD,
        (m1[2]*m2[0] + m1[3]*m2[2])%MOD,
        (m1[2]*m2[1] + m1[3]*m2[3])%MOD,
    };
}

mat matexp(ll e){
    if(e==0) return id;
    mat res = matexp(e/2);
    res = matmul(res, res);
    if(e%2) res = matmul(res, base);
    return res;
}

ll fib(ll n){
    mat res = matexp(n);
    return res.back();
}

int main(){
    ll n = 1028470923384701; // 0-based: fib(0) = 1, fib(1) = 1, fib(2) = 2,...
    println("fib(n) {}", fib(n));
}