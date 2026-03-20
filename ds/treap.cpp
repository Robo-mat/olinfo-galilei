#include<bits/stdc++.h>
using namespace std;
using ll = long long;
 
//usare un treap per operazioni su array
//nodi ordinati per pos nell'array
//cosa cambia? valori
//mi salvo in ogni nodo la dimensione del sottoalbero
 
struct treap;
 
void propag (treap *T);
 
struct treap{
    treap *L, *R;
    int val, pri;
    ll sm, sz; 
    bool tag;
    treap(){}
    treap(int x){
        L = nullptr;
        R = nullptr;
        val = x;
        sz = 1;
        sm = x;
        pri = rand();
    }
    treap *join(treap *_L, treap *_R){
        propag(L);
        propag(R);
        L = _L;
        R = _R;
        sz=1;
        if(L) sz += L->sz;
        if(R) sz += R->sz;
        sm = val;
        if(L) sm += L->sm;
        if(R) sm += R->sm;
        return this;
    }
};
 
void propag( treap *T){
    if(!T)return;
    if(!(T->tag))return;
    swap(T->L, T->R);
    T->tag = 0;
    if(T->L) (T->L)->tag ^= 1;
    if(T->R) (T->R)->tag ^= 1;
}
 
int tSz(treap *T){
    if(T)return T->sz;
    return 0;
}
 
pair<treap*, treap*> split(treap *T, int i){
    if(!T) return {nullptr,nullptr};
    propag(T);
    ll ti = tSz(T->L);
    if(ti < i){
        auto [RL, RR] = split(T->R, i-ti-1);
        return {T->join(T->L, RL), RR};
    }
    else {
        auto [LL, LR] = split(T->L, i);
        return {LL, T->join(LR, T->R)};
    }
}
 
treap *merge(treap *L, treap *R){
    propag(L);
    propag(R);
    if(!R)return L;
    if(!L)return R;
    if(L->pri > R->pri){
        return L->join(L->L, merge(L->R, R));
    }
    else{
        return R->join(merge(L, R->L), R->R);
    }
}
 
const int MAXN = 1e6;
 
treap *prealloc = new treap[MAXN];
 
treap *insert(treap *T, int x, int i){
    propag(T);
    auto[L, R] = split(T, i);
    treap *X = prealloc;
    prealloc++;
    *X = treap(x);
    auto Y = merge(L, merge(X, R));
    return Y;
}
 
ostream& operator << (ostream& out, treap* T){
    if(!T)return out;
    propag(T);
    return out<<T->L<<T->val<<' '<<T->R;
}
 
int main(){
    //freopen("output.txt", "w", stdout);
    int N, Q;
    cin >> N >> Q;
    vector<int> X(N);
    for(auto&a:X)cin >> a;
 
    treap *root = NULL;
 
    for(int i = 0; i<N; i++){
        root = insert(root, X[i], i);
        //cout<<root<<'\n';
    }
    
    while(Q--){
        int t, a, b;
        cin >> t >> a >> b;
        a--; b--;
        propag(root);
        auto [TL, TR] = split(root, b+1);
        auto [TLL, TM] = split(TL, a);
        propag(TM);
        propag(TLL); 
        propag(TR);
        if(t == 2){
            cout << ((TM)? TM ->sm : 0) << '\n';  
        }
        else{
            TM->tag = true;
        }
        TL = merge(TLL, TM);
        root = merge(TL, TR);
    }
}