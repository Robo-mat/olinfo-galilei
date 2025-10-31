#include <bits/stdc++.h>

#define  forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

/* stampa di un vector */
template<typename T>
ostream& operator<<(ostream &o, const vector<T> &v){
    o<<"[";
    forall(i, 0, v.size()){
        if(i!=0) o<<" ";
        o<<v[i];
    }
    o<<"]";
    return o;
}

/* stampa di un array */
template<typename T, size_t N>
ostream& operator<<(ostream &o, const array<T, N> &a){
    o<<"(";
    forall(i, 0, N){
        if(i!=0) o<<" ";
        o<<a[i];
    }
    o<<")";
    return o;
}

int main(){
    vector<int> v = {1,2,3};
    cout<<"v = "<<v<<"\n"; // out: "v = [1 2 3]"

    array<int, 4> a = {1,2,3,4};
    cout<<"a = "<<a<<"\n"; // out: "a = (1 2 3 4)"
}