#include<bits/stdc++.h>
using namespace std;

int main(){
    int a,b,c;
    cin>>a>>b>>c;
    if(a==b && b==c){
        cout<<"1";
        return 0;
    }else if(a!=b && b!=c && a!=c){
        cout<<"6";
        return 0;
    }else {
        cout<<"3";
        return 0;
    }
}