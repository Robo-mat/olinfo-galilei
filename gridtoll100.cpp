#include<bits/stdc++.h>
using namespace std;

int main(){
    long long int N;
    cin >> N;
    for(long long int i = 0; i < N; i++){
        long long int a, b, c;
        cin >> a >> b >> c;
        if((b - 1) + b * (a - 1) == c) cout << "YES" << endl;
        else cout << "NO" << endl;
    }
    return 0;
}