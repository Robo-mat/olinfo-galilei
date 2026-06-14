/*
FFT iterativo, più veloce

Difficoltà: ****
Importanza: **

teoria:
 - https://cp-algorithms.com/algebra/fft.html

problemi:
 - vedi fft.cpp
*/

#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

#define ssize(x) (int)(x).size()

using namespace std;

using ll = long long;

using vi = vector<int>;
using vl = vector<ll>;

using ft = long double;
using cx = complex<ft>;

constexpr ll MAXN = 1<<20;

constexpr ft pi = 3.14159265358979323846264338327950288;

cx tmp[MAXN];

vi P;

void calc_perm(int N) {
    if(ssize(P) == N) return; // già calcolato

    P.resize(N);
    iota(P.begin(), P.end(), 0);
    
    for(int i=1, j=0; i<N; i++) {
        int b = N>>1;
        for(; j&b; b>>=1)
            j^=b;
        j^=b;

        P[i] = j;
    }
}

void apply_perm(int N, cx arr[]) {
    vi p(P.begin(), P.end());
    for(int i=0;;) {
        while(i<N && p[i]==i) i++;
        if(i==N) break;

        swap(arr[i], arr[p[i]]);
        swap(p[i], p[p[i]]);
    }
}

void fft(int N, cx arr[], bool inv) {

    apply_perm(N, arr);

    for(int n=2; n<=N; n*=2) {
        cx w = polar(1.0l, 2*pi/n * (inv? -1 : 1));

        for(int i=0; i<N; i+=n) {
            cx z = 1;
            for(int j=0; j<n/2; j++) {
                cx x = arr[i+j];
                cx y = z * arr[i+j+n/2];
                
                arr[i+j] = x + y;
                arr[i+j+n/2] = x - y;
                z *= w;
            }
        }
    }

    if(inv) forall(i, 0, N) arr[i]/=N;
}

vl product(const vl &a, const vl &b) {
    
    int N = 1;
    int M = ssize(a) + ssize(b);
    for(; N<M; N*=2);

    calc_perm(N);

    cx *arr = tmp;

    forall(i, 0, N) {
        arr[i] = {(ft)(i>=ssize(a)? 0 : a[i]), (ft)(i>=ssize(b)? 0 : b[i])};
    }

    fft(N, arr, 0);

    forall(i, 0, N)
        arr[i] *= arr[i];

    fft(N, arr, 1);

    vl c(N);

    forall(i, 0, N)
        c[i] = llround(0.5l * imag(arr[i]));

    return c;
}

int main() {
    
    vl a = {2, 3, 4, 1}; // x^3 + 4x^2 + 3x + 2
    vl b = {1, 2, 2}; // 2x^2 + 2x + 1
    
    vl c = product(a, b);
    c.resize(ssize(a)+ssize(b)-1);

    vl cexp = {2, 7, 14, 15, 10, 2}; // a*b = 2x^5 + 10x^4 + 15x^3 è 14x^2 + 7x + 2

    assert(c == cexp); 
}
