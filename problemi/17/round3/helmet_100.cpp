#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=s; i<(e); i++)

using namespace std;

using vi = vector<int>;
using ll = long long;

using pt = complex<ll>;

#define x real()
#define y imag()

ll norm(pt a) {
    return a.x*a.x + a.y*a.y;
}

int ask(int i, int j) {
    cout<<"? "<<i<<" "<<j<<"\n";
    cout.flush();
    bool ans;
    cin>>ans;
    return ans? j:i;
}

int main() {

    int N;
    cin>>N;

    vector<pt> P(N);

    int X, Y;
    pt B = {0,0};
    pt Nc = {N, 0};

    forall(i, 0, N) {
        cin>>X>>Y;
        P[i] = {X, Y};
        B += P[i];
    }

    vector<bool> T(N);

    int count = N;
    while(count>1) {
        int p1=-1, p2=-1;
        Nc = {count, 0};

        forall(i, 0, N) {
            if(T[i]) continue;
            if(p2==-1 || norm(P[i]*Nc - B) < norm(P[p2]*Nc-B)) p2 = i;
            if(p1==-1 || norm(P[p2]*Nc - B) < norm(P[p1]*Nc-B)) swap(p1, p2);
        }

        if(norm(P[p2]*Nc - B) < norm(P[p1]*Nc-B)) swap(p1, p2);
        
        int res = ask(p1, p2);
        int other = p1+p2-res;

        B = {0,0};

        forall(i, 0, N) {
            if(T[i]) continue;
            if(norm(P[i]-P[res]) > norm(P[i]-P[other])){
                T[i] = 1;
                count--;
            } else {
                B += P[i];
            }
        }
    }

    forall(i, 0, N) {
        if(!T[i]) {
            cout<<"! "<<i<<"\n";
            break;
        }
    }

}