#include <bits/stdc++.h>

using namespace std;

using ll = long long;

using mat = array<ll, 4>;

const ll MOD = 1e9 + 7;

mat matmul(mat m1, mat m2){
    return {
        (m1[0]*m2[0] + m1[1]*m2[2])%MOD,
        (m1[0]*m2[1] + m1[1]*m2[3])%MOD,
        (m1[2]*m2[0] + m1[3]*m2[2])%MOD,
        (m1[2]*m2[1] + m1[3]*m2[3])%MOD,
    };
}

mat base = {0, 1, 1, 1};
mat id   = {1, 0, 0, 1};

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
    ll n = 1029203932302; // 0-based: fib(0) = 1, fib(1) = 1, fib(2) = 2,...
    println("fib(n) {}", fib(n));
}