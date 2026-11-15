/*
Funzioni varie di geometria: vettori, area di un poligono,
point in polygon, convex hull,...

NOTA: in tutto il file, i poligoni sono rappresentati come array di vertici
      con il primo di essi ripetuto alla fine.


Difficoltà: ***
Importanza: ***

Teoria:
 - https://wiki.olinfo.it/2024/geocomp.pdf

Problemi:
 - https://training.olinfo.it/task/triangoli
 - https://cses.fi/problemset/task/2193 (e altri dalla sezione geometria di cses)
*/

#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using ft = double;

using pt = complex<ll>;
#define x real()
#define y imag()

#define sz(x) (int)(x.size())

// norm(p) = |p|^2

ll norm(pt p) {
    return p.x * p.x + p.y * p.y;
}

// abs(p) = |p|

ft abs(pt p) {
    return hypot(p.x, p.y);
}

// dist(a, b) = |a-b|

ft dist(pt a, pt b) {
    return abs(a - b);
}



pt rot90(pt p) {
    return {-p.y, p.x};
}

pt rot90(pt p, pt c) {
    return c + rot90(p-c);
}


/*
dot(a, b) = |a| * |b| * cos(θ)

dot(a, b) = 0  se |θ| = 90° (a ⊥ b)
          > 0  se |θ| < 90°
          < 0  se |θ| > 90°

dot(a, b)  =  dot(b, a)
dot(a, -b) = -dot(a, b)
*/

ll dot(pt a, pt b) {
    return a.x * b.x + a.y * b.y; // x,x,y,y
}

/*
perp(a, b) = 1  se ab ⊥ bc (o a=b o b=c)
             0 altrimenti
*/

bool perp(pt a, pt b, pt c) {
    return dot(b-a, c-b) == 0;
}


/*
cross(a, b) = |a| * |b| * sin(θ)

cross(a, b) = 0  se θ = 0°
            > 0  se θ > 0°
            < 0  se θ < 0°

cross(a, b)  = -cross(b, a)
cross(a, -b) = -cross(a, b)
*/

ll cross(pt a, pt b) {
    return a.x * b.y - a.y * b.x; // x,y,y,x
}

/*
side(p, a, b) = 0 se p,a,b allineati
              > 0 se p è a "sinistra" di ab
              < 0 se p è a "destra" di ab
                        (guardando da a verso b)

side(p, a, b) = -side(p, b, a)
*/

ll side(pt p, pt a, pt b) {
    return cross(b-a, p-a);
}


/*
aligned(a, b, c) = 1  se a,b,c allineati
                   0 altrimenti
*/
bool aligned(pt a, pt b, pt c) {
    return side(a, b, c) == 0;
}

/*
insideT(p, T) = 1  se p è nel triangolo T
                0  altrimenti
*/

bool insideT(pt p, array<pt, 3> T) {
    ll s1 = side(T[0], T[1], p);
    ll s2 = side(T[1], T[2], p);
    ll s3 = side(T[2], T[0], p);
    bool c1 = s1==0 || s2==0 || (s1>0)==(s2>0);
    bool c2 = s2==0 || s3==0 || (s2>0)==(s3>0);
    bool c3 = s3==0 || s1==0 || (s3>0)==(s1>0);
    return c1 && c2 && c3;
}

/*
on_segment(p, a, b) = 1  se p è nel segmento ab (p,a,b allineati e p tra a e b)
                      0  altrimenti
*/

bool on_segment(pt p, pt a, pt b) {
    return (side(p, a, b) == 0) && (dot(a-p, b-p)<=0);
}


bool intersect_ray(pt p, pt a, pt b) {
    return ((a.y >= p.y) - (b.y >= p.y)) * side(p, a, b) > 0;
}

/*
inside(p, P) = 0  se p non è dentro P
               1  se p è dentro P
               2  se p è sul perimetro di P
*/

int inside(pt p, const vector<pt> &P) { // P[0] == P[N-1] (il primo punto è duplicato)

    int inter = 0; // #intersezioni

    for(int i=0; i<sz(P)-1; i++) {
        if(on_segment(p, P[i], P[i+1])) return 2; // 2: sul perimetro
        inter += intersect_ray(p, P[i], P[i+1]);
    }

    return inter % 2; // #intersezioni pari: fuori, dispari: dentro
}


// areaT(T) = 2*(area del triangolo T)

ll areaT(array<pt, 3> T) {
    return abs(cross(T[1]-T[0], T[2]-T[0]));
}


// area(P) = 2*(area del poligono P)

ll area(const vector<pt> &P) {
    ll a = 0;
    for(int i=0; i<sz(P)-1; i++)
        a += cross(P[i], P[i+1]);
    return abs(a);
}


// boundary lattice points
// blp(P) = #punti a coordinate intere sul perimetro di P

ll blp(const vector<pt> &P) {
    ll bp = 0;
    for(int i=0; i<sz(P)-1; i++) {
        bp += gcd(P[i].x-P[i+1].x, P[i].y-P[i+1].y);
    }
    return bp;
}


// internal lattice points
// ilp(P) = #punti a coordinate intere all'interno di P (e NON sul perimetro)
// A = I + B/2 - 1

ll ilp(const vector<pt> &P) {
    return (area(P) - blp(P) + 2)/2;
}

// controlla la convessità = ogni angolo è nella stessa direzione

bool is_convex(const vector<pt> &P) {
    ll s = side(P[sz(P)-2], P[0], P[1]);
    
    for(int i=1; i<sz(P)-1; i++) {
        ll s2 = side(P[i-1], P[i], P[i+1]);
        
        if(s == 0) s = s2;
        if(s2 == 0) continue;
        if((s2>0) != (s>0)) return 0;
    }

    return 1;
}

/*
convex hull
input: insieme di punti (non rappresenta un poligono => NO ripetizione del primo punto)
output: convex hull (è un poligono => ripetizione del primo punto)
*/

vector<pt> convex_hull(vector<pt> &P) {
    sort(P.begin(), P.end(), [&](const pt &a, const pt &b) {
        return (a.x != b.x)? a.x<b.x : a.y<b.y;
    });
    
    vector<pt> H;

    for(int i=0; i<sz(P); i++) {
        while(sz(H) >= 2 && side(P[i], H[sz(H)-2], H.back())<0)
            H.pop_back();
        H.push_back(P[i]);
    }

    // ignora l'ultimo punto per evitare di metterlo due volte
    // MA non ingorare il primo che va invece ripetuto
    for(int i=sz(P)-2; i>=0; i--) {
        while(sz(H) >= 2 && side(P[i], H[sz(H)-2], H.back())<0)
            H.pop_back();
        H.push_back(P[i]);
    }

    return H;
}

void input_point(pt &p) {
    ll X, Y;
    cin>>X>>Y;
    p = {X, Y};
}

void input_poly(int &N, vector<pt> &P) {
    cin>>N;
    ll X, Y;
    for(int i=0; i<N; i++) {
        cin>>X>>Y;
        P.emplace_back(X, Y);
    }
    P.push_back(P[0]);
}

int main() {
    int N;
    vector<pt> P;
    
    input_poly(N, P);
    
}