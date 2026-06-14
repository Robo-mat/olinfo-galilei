/*
Applicazione del segment tree (o, in questo caso, fenwick tree ma non cambia)
È un set che permette di acedere all'i-esimo elemento più piccolo
sapendo in precedenza tutti i valori che saranno mai inseriti (necessario per fare index compression)

Difficoltà: ***
Importanza: ***

teoria: /

problemi:
 - https://training.olinfo.it/task/tai_gita
*/

#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using vi = vector<int>;
using vl = vector<ll>;

struct indexed_set { // elementi: interi da 0 a N-1
    int N;
    vi F, S; // F: fenwick, S: valori effettivi

    indexed_set() {};
    indexed_set(int n) {
        init(n);
    }

    void init(int n){
        N = n;
        F.resize(N+1);
        S.resize(N);
    }

    void upd(int i, int val){
        S[i] += val;
        i++;
        while(i<=N){
            F[i] += val;
            i += i&(-i);
        }
    }

    int sum(int i){
        i++;
        int s = 0;
        while(i>0){
            s += F[i];
            i -= i&(-i);
        }
        return s;
    }

    void insert(int n){
        // if(S[n]>0) return; // senza e' un multiset
        upd(n, 1);
    }

    void remove(int n){
        if(S[n] == 0) return;
        upd(n, -1);
    }

    int key_by_index(int i) {
        i++;
        int l=0, r=N;
        int mid, mid_sum;
        
        while(r-l>1){
            mid = (l+r)/2;
            mid_sum = sum(mid);

            if(mid_sum==i && S[mid]>0)
                return mid;
            
            if(mid_sum<i) l = mid+1;
            else r = mid;
        }
        
        return l;
    }

    int index_of_key(int n){
        return sum(n-1);
    }

    bool contains(int n){
        return S[n] > 0;
    }
};

struct index_compression {
    int N;
    vl V;

    index_compression(int n, const vl &v): N(n), V(v) {
        sort(V.begin(), V.end());
    }

    int get_index(ll n){
        return lower_bound(V.begin(), V.end(), n) - V.begin();
    }

    ll get_elem(int i){
        return V[i];
    }
};


int main(){

    vl v = {3,7,2,5,1};
    int N = 5;

    index_compression ic(N, v);
    indexed_set S(5);

    S.insert(ic.get_index(7));

    assert(S.index_of_key(ic.get_index(7)) == 0);
    assert(ic.get_elem(S.key_by_index(0)) == 7);

    S.insert(ic.get_index(1));
    S.insert(ic.get_index(3));

    assert(S.index_of_key(ic.get_index(7)) == 2);
    assert(ic.get_elem(S.key_by_index(0)) == 1);
}