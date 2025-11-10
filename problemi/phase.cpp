#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main (){
    ll n,m;
    cin>>n>>m;
    vector<ll> v(n);
    for(ll i=0;i<n;i++){
        cin>>v[i];
    }
    sort(v.begin(),v.end());
    ll max=-1;
    ll imax=0;
    for(ll i=1;i<n;i++){
        if(v[i]-v[i-1]>max){
            max=v[i]-v[i-1];
            imax=i;
        }
    }
    if(v[n-1]-v[0]<=m-v[imax]+v[imax-1]){
        cout<<v[n-1]-v[0]<<endl;
        for(ll i=v[0];i<v[n-1];i++){
            cout<<i<<" ";
        }
    }else{
        cout<<m-v[imax]+v[imax-1]<<endl;
        for(ll i=v[imax];i<m;i++){
            cout<<i<<" ";
        }
        for(ll i=0;i<v[imax-1];i++){
            cout<<i<<" ";
        }
    }
    return 0;
}