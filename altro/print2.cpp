#include <bits/stdc++.h>

#define DEBUG

#ifdef DEBUG
    #define debug(...) print(cerr, __VA_ARGS__)
#else
    #define debug(...)
#endif

using namespace std;

int main(){
    
    int a=0, b=1, c=2, d=3;

    //cout<<"a "<<a<<"\tb "<<b<<"\tc "<<c<<"\td "<<d<<"\n";

    debug("a {:^5}b {:^5}c {:^5}d {:^5}\n", a, b, c, d);

    vector<int> v = {1,2,3,4,5};

    /* for(int i:v)cout<<i<<" ";
    cout<<"\n"; */

    debug("{}\n", v);

    stack<int> pq;
    pq.push(10);
    pq.push(6);
    pq.push(4);
    pq.push(7);

    debug("{}\n", pq);
}