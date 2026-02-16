#include <bits/stdc++.h>
using namespace std;

int main (){
    int a,b;
    cin>>a>>b;
    cout<<min(min(a,b),(a+b)/4);
    return 0;
}