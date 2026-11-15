/*
FFT (Fast Fourier Transform)
In teoria serve a moltiplicare polinomi velocemente,
in pratica si usa per molte cose diverse

Difficoltà: ****
Importanza: **

Teoria:
 - https://wiki.olinfo.it/it/lezioni/advanced/fft

Problemi:
 - https://cses.fi/problemset/task/2113/
 - https://cses.fi/problemset/task/2112
 - https://cses.fi/problemset/task/2111
 - https://training.olinfo.it/task/ois_pairinganalysis
*/

#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

#define ssize(x) (int)(x).size()

using namespace std;

using ll = long long;

using vl = vector<ll>;

using ft = long double;
using cx = complex<ft>;

constexpr ll MAXN = 1<<20;

constexpr ft pi = 3.14159265358979323846264338327950288;

cx tmp[2*MAXN]; // [0, MAXN) serve per l'algoritmo, [MAXN, 2*MAXN) tiene l'array da trasformare

void fft(int N, cx w, cx arr[], int step) {
    if(N == 1) return;

    fft(N/2, w*w, arr, 2*step);
    fft(N/2, w*w, arr+step, 2*step);

    forall(i, 0, N)
        tmp[i] = arr[i*step];

    cx z = 1.0;
    forall(i, 0, N/2) {
        arr[i*step]       = tmp[2*i] + z * tmp[2*i+1];
        arr[(i+N/2)*step] = tmp[2*i] - z * tmp[2*i+1];
        z *= w;
    }
}

void fft(int N, cx arr[]) {
    cx w = polar(1.0l, 2*pi/N);
    fft(N, w, arr, 1);
}

void ifft(int N, cx arr[]) {
    cx w = polar(1.0l, -2*pi/N);
    
    fft(N, w, arr, 1);

    forall(i, 0, N)
        arr[i] /= N;
}

vl product(const vl &a, const vl &b) {
    
    int N = 1;
    int M = ssize(a) + ssize(b);
    for(; N<M; N*=2);

    cx *arr = tmp+MAXN;

    forall(i, 0, N) {
        arr[i] = {(ft)(i>=ssize(a)? 0 : a[i]), (ft)(i>=ssize(b)? 0 : b[i])};
    }

    fft(N, arr);

    forall(i, 0, N)
        arr[i] *= arr[i];

    ifft(N, arr);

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
