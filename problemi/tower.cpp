#include <bits/stdc++.h>

#define debug(...) //prinln(cerr, __VA_ARGS__)

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using ll = long long;
using vl=vector<ll>;

using uint = unsigned int;

int main(){

    uint N, S;
    cin>>N>>S;
    
    assert(N<=30);

    vector<uint> A(N);
    for(int i=0; i<N; i++)
        cin>>A[i];

    uint res = UINT_MAX;
    for(int i=0;i<(1<<N); i++){
        int s = 0;
        for(int j=0; j<=N; j++){
            if(i&(1<<j))
                s += A[j];
        }
        if(s==S){
            res &= i;
        }
    }

    for(int j=0; j<N; j++){
        if(res&(1<<j))
            cout<<"YES\n";
        else
            cout<<"NO\n";
    }
}
