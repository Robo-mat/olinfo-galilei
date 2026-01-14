#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=s; i<(e); i++)

using namespace std;

using ll = long long;
using vi = vector<int>;
using vl = vector<ll>;


using all = array<ll, 2>;

int main() {

    int N, M;

    cin>>N;
    vl S(N);
    

    for(ll &i:S) cin>>i;
    
    cin>>M;
    vector<all> C(M);

    forall(i, 0, M)
        cin>>C[i][0];
    forall(i, 0, M)
        cin>>C[i][1];
        

    sort(C.rbegin(), C.rend());
    
    vl P(N+1);

    int ic = 0;

    for(int i=N; i>0; i--) {
        if(i!=N) P[i] = P[i+1];
        if(ic<M && C[ic][0]==i) P[i] = max(P[i], C[ic][1]);
        while(ic<M && C[ic][0] ==i) ic++;
    }

    ll s = 0;
    int c = 0;
    int ans = 0;

    forall(i, 0, N) {
        s += S[i];
        c++;

        if(P[c] < s) {
            assert(i!=0);
            //cout<<"take "<<c<<"\n";
            ans++;
            s = S[i];
            c = 1;
        }
    }

    //cout<<"take "<<c<<"\n";

    ans++;
    cout<<ans<<"\n";
}