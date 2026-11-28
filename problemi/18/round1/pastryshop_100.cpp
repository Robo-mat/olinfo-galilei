#include <bits/stdc++.h>
using namespace std;

int main (){
    long long int n;
    long long int k;
    cin>>n>>k;
    if(n==k){
        cout<<"0"<<endl;
        return 0;
    }
    vector<long long int> v(n);
    for(long long int i=0;i<n;i++){
        cin>>v[i];
    }
    sort(v.begin(),v.end());
    long long int ans=v[n-1]-v[0];
    for(long long int i=0;i<=k;i++){
        long long int tmp=v[n-1-(k-i)]-v[i];
        if(tmp<ans){
            ans=tmp;
        }
    }
    cout<<ans<<endl;
    return 0;
}