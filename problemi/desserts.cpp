#include <bits/stdc++.h>

using namespace std;


using vi = vector<int>;
using ll = long long;

int main() {
    ll N, P;

    cin>>N>>P;

    vi S(N), F(N);
    for(int i=0; i<N; i++) {
        cin>>S[i];
    }

    for(int i=0; i<N; i++) {
        cin>>F[i];
    }

    vi S1;

    for(int i=0; i<N; i++) {
        if(F[i] == P) S1.push_back(S[i]);
    }

    sort(S1.begin(), S1.end());

    int Q;
    cin>>Q;

    for(int q=0; q<Q; q++) {
        int l,r,k;
        cin>>l>>r>>k;

        int i1 = lower_bound(S1.begin(), S1.end(), l) - S1.begin();
        int i2 = upper_bound(S1.begin(), S1.end(), r) - S1.begin();
        cout<<((i2-i1>=k)? "YES":"NO")<<"\n";
    }

}