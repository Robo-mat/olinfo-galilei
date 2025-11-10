#include <bits/stdc++.h>
using namespace std;

int main (){
    int n;
    cin>>n;
    string s;
    cin>>s;
    int sum=0;
    int ans=0;
    int piano=0;
    for(int i=0;i<n;i++){
        if(s[i]=='U'){
            sum-=11;
        }
        if(s[i]=='D'){
            sum+=9;
        }
        if(s[i]=='B'){
            sum+=10;
        }
        if(s[i]=='H'){
            piano++;
        }
        if(sum<=0){
            while(sum<=0 && piano>0){
                sum+=10;
                piano--;
                ans++;
            }
            if(sum<=0){
                cout<<"-1"<<endl;
                return 0;
            }
        }
    }
    cout<<ans<<endl;
    return 0;
}