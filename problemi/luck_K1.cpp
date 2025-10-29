#include <bits/stdc++.h>

#ifdef DEBUG
    #define debug(...) println(cerr, __VA_ARGS__)
#else
    #define debug(...)
#endif

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

int K, C;

int main(){
    cin>>K>>C;

    string K1;
    cin>>K1;

    string concat = K1;
    if(K1.substr(0, 3) == K1.substr(1))
        concat = K1.substr(0, 1);
    else if(K1.substr(0, 2) == K1.substr(2))
        ;
    else if(K1[0] == K1[3])
        concat = K1.substr(1);

    cout<<K1;
    forall(i, 0, (C-4)/concat.size()){
        cout<<concat;
    }
    cout<<K1.substr(0, (C-4)%concat.size())<<"\n";
}
