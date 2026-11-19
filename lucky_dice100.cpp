#include <bits/stdc++.h>
using namespace std;

int main (){
    int n;
    cin>>n;
    int primo=0,secondo=0,par=0;
    for(int i=0; i<n;i++){
        int a,b,c,d;
        cin>>a>>b>>c>>d;
        if(b<a){
            swap(a,b);
        }
        int sx,dx;
        if(a!=b){
            sx=a*10+b;
        }
        if(c>d){
            swap(c,d);
        }
        if(c!=d){
            dx=c*10+d;
        }
        if(a==b && c!=d){
            primo++;
            continue;
        }else if(a!=b && c==d){
            secondo++;
            continue;
        }else if(a==b && c==d){
            if(a>c){
                primo++;
                continue;
            }else if(c>a){
                secondo++;
                continue;
            }else{
                par++;
                continue;
            }
        }
        if(sx>dx){
            primo++;
            continue;
        }else if(sx<dx){
            secondo++;
            continue;
        }else{
            par++;
            continue;
        }
    }
    cout<<primo<<" "<<secondo<<" "<<par;
    return 0;
}