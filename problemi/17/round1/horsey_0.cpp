#include <bits/stdc++.h>

#define debug(...) //prinln(cerr, __VA_ARGS__)

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using ll = long long;
using vl=vector<ll>;

ll gcd(ll a, ll b){
    if(a>b) swap(a,b);
    if(a==0) return b;
    return gcd(b%a, a);
}

int main() {
    
    int T;
    cin>>T;
    for(int t=0; t<T; t++){
        ll N, M, H, W;
        cin>>N>>M>>H>>W;

        if(gcd(W, H) != 1){
            cout<<"NO\n";
            continue;
        }

        if((W+H)%2 == 0){
            cout<<"NO\n";
            continue;
        }

        if(W+H+1 > min(N, M)){
            cout<<"NO\n";
            continue;
        }

        cout<<"YES\n";
    }
}