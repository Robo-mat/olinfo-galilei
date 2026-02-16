#include<bits/stdc++.h>
using namespace std;

int main(){
    int T; cin >> T;
    while(T--){
        int N, K;
        cin >> N >> K;
        if(K==1){
            cout << "Alice\n";
            continue;
        }
        if(K==2){
            if(N%3==1)cout << "Bob\n";
            else cout << "Alice\n";
            continue;
        }
        if(N<=K){
            cout<<"Bob\n";
            continue;
        }
        if(N%(K+1)==0){
            if((2*(N/(K+1)))%K==0)cout<<"Alice\n";
            else cout << "Bob\n";
            continue;
        }
        if(N%(K+1)==1){
            if((2*(N/(K+1))+1)%K==0)cout<<"Alice\n";
            else cout << "Bob\n";
            continue;
        }
        int l = N/(K+1);
        l*=2; l++;
        if(l%K==0 || (l+1)%K==0)cout << "Alice\n";
        else cout << "Bob\n";
    }
}