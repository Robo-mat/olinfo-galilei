#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using vi = vector<int>;

struct ordered_set { // elementi: interi da 0 a N-1
    int N;
    vi T, S;

    ordered_set() {};
    ordered_set(int N) {
        init(N);
    }

    void init(int N){
        this->N = N;
        T.resize(N+1);
        S.resize(N);
    }

    void upd(int i, int val){
        S[i] += val;
        i++;
        while(i<=N){
            T[i] += val;
            i += i&(-i);
        }
    }

    void add(int n){
        //cerr<<"add "<<i<<"\n";
        upd(n, 1);
    }

    void remove(int n){
        //cerr<<"rm "<<i<<"\n";
        upd(n, -1);
    }

    int sum(int i){
        i++;
        int s = 0;
        while(i>0){
            s += T[i];
            i -= i&(-i);
        }
        return s;
    }

    int key_by_index(int i) {
        i++;
        int l=0, r=N;
        int mid, mid_sum;
        
        while(r-l>1){
            mid = (l+r)/2;
            mid_sum = sum(mid);

            if(mid_sum==i && S[mid] == 1)
                return mid;
            
            if(mid_sum<i) l = mid+1;
            else r = mid;
        }
        
        return l;
    }

    int index_of_key(int n){
        return sum(n-1);
    }
};

int main(){

    ordered_set S(5);
    S.add(3);

    assert(S.index_of_key(3) == 0);
    assert(S.key_by_index(0) == 3);

    S.add(4);
    S.add(0);

    assert(S.index_of_key(4) == 2);
    assert(S.key_by_index(0) == 0);
}