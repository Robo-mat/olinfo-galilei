/*
funzione Z e prefix

Difficoltà: ****
Importanza: **

teoria:
 - pdf di Carlin, pag. 6 (prefix), 13 (Z)

problemi:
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

int main(){
    string s = "abacababa";
    int N = s.size();

    vi true_z = {0, 0, 1, 0, 3, 0, 3, 0, 1};
    vi z = Z(N, s);
    assert(z == true_z);


    vi true_pref = {0, 0, 1, 0, 1, 2, 3, 2, 3};
    vi pref = prefix(N, s);
    assert(pref == true_pref);
}