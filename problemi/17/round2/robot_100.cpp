#include <bits/stdc++.h>
using namespace std;

int main (){
    int n,m,k;
    cin>>n>>m>>k;
    vector<vector<int>>v(n,vector<int>(m,0));
    string g;
    int g1;
    int x=0,y=0;
    int c=1;
    cin>>g;
    g1=g.size();
    v[0][0]++;
    for(int i=0;i<g1;i++){
        char a=g[i];
        if(a=='D'){
            y++;
        }else if(a=='U'){
            y--;
        }else if(a=='R'){
            x++;
        }else {
            x--;
        }
        if(v[y][x]==0){
            c++;
        }
        v[y][x]++;
    }
    k-=max((m*n-c),0);
    if(k<1){
        cout<<g1;
        return 0;
    }
    int ans=0;
    while(k>0){
        if(v[y][x]>1){
            v[y][x]--;
        }else{
            v[y][x]--;
            k--;
        }
        char a=g[g.size()-1];
        if(a=='D'){
            y--;
        }else if(a=='U'){
            y++;
        }else if(a=='R'){
            x--;
        }else {
            x++;
        }
        g.erase(g.size()-1);
        ans++;
    }
    cout<<g.size();
}