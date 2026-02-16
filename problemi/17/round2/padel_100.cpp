#include <bits/stdc++.h>
using namespace std;

int main (){
    ifstream in ("input.txt");
    ofstream out ("outptut.txt");
    int t;
    in>>t;
    for(int i=0;i<t;i++){
        int n,c=0;
        in>>n;
        vector<int> v(n);
        for(int i=0;i<n;i++){
            in>>v[i];
        }
        int t1=0,t2=0,sx=n-1,dx=n-1;
        while(sx>=0){
            if (t1<4 && t2<4){
                if(v[sx]==1){
                    t1++;
                }else{
                    t2++;
                }
                sx--;
            }else if (t1-t2>1 && t1>3 || t2-t1>1 && t2>3){
                c++;
                t1=0;
                t2=0;
                dx=sx;
            }else if(v[dx]==1 && t2-t1>0 || v[dx]==2 && t1-t2>0){
                c++;
                t1=0;
                t2=0;
                dx=sx;
            }else if(v[sx]==1 && t1-t2>0 || v[sx]==2 && t2-t1>0){
                c++;
                t1=0;
                t2=0;
                sx--;
                dx=sx;
            }else{
                if(v[dx]==1){
                    t1--;
                }else{
                    t2--;
                }
                dx--;
            }
        }
        if (t1<4 && t2<4){
            if(v[sx]==1){
                t1++;
            }else{
                t2++;
            }
            sx--;
        }else if (t1-t2>1 && t1>3 || t2-t1>1 && t2>3){
            c++;
            t1=0;
            t2=0;
            dx=sx;
        }else if(v[dx]==1 && t2-t1>0 || v[dx]==2 && t1-t2>0){
            c++;
            t1=0;
            t2=0;
            dx=sx;
        }else if(v[sx]==1 && t1-t2>0 || v[sx]==2 && t2-t1>0){
            c++;
            t1=0;
            t2=0;
            sx--;
            dx=sx;
        }else{
            if(v[dx]==1){
                t1--;
            }else{
                t2--;
            }
            dx--;
        }
        cout<<c<<endl;
    }

}