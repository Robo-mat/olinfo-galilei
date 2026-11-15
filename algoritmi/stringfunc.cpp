/*
Z function, prefix function e suffix array

Difficoltà: ****
Importanza: **

Teoria:
 - pdf di Carlin, pag. 6 (prefix), 13 (Z)
 - https://cp-algorithms.com/string/suffix-array.html

Problemi:
 - nessuno, usa hashing
*/

#include <bits/stdc++.h>

using namespace std;

using vi = vector<int>;

vi Z(int N, const string &s){
    int l=0, r=0;
    vi z(N);
    z[0] = 0;
    
    for(int i=1; i<N; i++){

        z[i] = i<r? min(z[i-l], r-i) : 0;

        while(i+z[i]<N && s[i+z[i]] == s[z[i]])
            z[i]++;
        
        if(i+z[i] > r)
            l=i, r=i+z[i];
    }

    return z;
}

vi prefix(int N, const string &s){

    vi pref(N);
    pref[0] = 0;
    
    for(int i=1; i<N; i++){
        int l = pref[i-1];
        
        while(l>0 && s[i] != s[l])
            l = pref[l-1];
        
        pref[i] = l + (s[i] == s[l]);
    }
    return pref;
}

vi suffix(int N, const string &s) {
    N++;

    vi cls(N);
    for(int i=0; i<N-1; i++)
        cls[i] = s[i] - 'a' + 1;
    cls[N-1] = 0;

    vi p(N);
    iota(p.begin(), p.end(), 0);
    sort(p.begin(), p.end(), [&](int a, int b){ return cls[a]<cls[b]; });

    int C = 27;

    vi cnt(max(C, N)), tmp(N);

    for(int k=1; k<N; k*=2) {

        for(int i=0; i<N; i++) {
            tmp[i] = p[i] - k;
            if(tmp[i] < 0) tmp[i] += N;
        }

        fill(cnt.begin(), cnt.begin()+C, 0);

        for(int i=0; i<N; i++)
            cnt[cls[i]]++;
        
        for(int i=1; i<C; i++)
            cnt[i] += cnt[i-1];
        
        for(int i=N-1; i>=0; i--)
            p[--cnt[cls[tmp[i]]]] = tmp[i];

        C = 0;
        tmp[p[0]] = C++;
        for(int i=1; i<N; i++) {
            if(cls[p[i]]!=cls[p[i-1]] || cls[(p[i]+k)%N]!=cls[(p[i-1]+k)%N])
                tmp[p[i]] = C++;
            else
                tmp[p[i]] = C-1;
        }

        swap(tmp, cls);
    }

    p.erase(p.begin());
    return p;
}

int main(){
    string s = "abacababa";
    int N = s.size();

    vi true_z = {0, 0, 1, 0, 3, 0, 3, 0, 1};
    vi z = Z(N, s);
    assert(z == true_z);

    vi true_pref = {0, 0, 1, 0, 1, 2, 3, 2, 3};
    vi pref = prefix(N, s);
    assert(pref == true_pref);

    vi true_suff = {8, 6, 4, 0, 2, 7, 5, 1, 3};
    vi suff = suffix(N, s);
    assert(suff == true_suff);
}