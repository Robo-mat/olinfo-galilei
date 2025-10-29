#include <bits/stdc++.h>

using namespace std;

int main(){

    cin.tie(0);
    ios::sync_with_stdio(0);

    string S1, S2, S3;
    cin>>S1>>S2>>S3;

    string res;

    int i1=0, i2=0, i3=0;
    while(i1<S1.size() || i2<S2.size() || i3<S3.size()){

        if(S1[i1] != S2[i2] || S1[i1]!=S3[i3]){
            cout<<"IMPOSSIBLE\n";
            return 0;
        }

        char c = S1[i1];

        int n1 = 0;
        while(i1<S1.size() && S1[i1] == c){
            n1++;
            i1++;
        }

        int n2 = 0;
        while(i2<S2.size() && S2[i2] == c){
            n2++;
            i2++;
        }

        int n3 = 0;
        while(i3<S3.size() && S3[i3] == c){
            n3++;
            i3++;
        }

        int n = n1+n2+n3 - min({n1,n2,n3}) - max({n1,n2,n3});
        res += string(n, c);
    }

    cout<<res<<"\n";
}