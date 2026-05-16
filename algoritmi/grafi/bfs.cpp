#include<bits/stdc++.h>
using namespace std;

//grafo orientato non pesato

int main(){
    int N; // N e' il numero di nodi
    cin >> N;
    vector<vector<int>> adj(N);
    int M; // M e il numero di archi
    cin >> M;
    int P; // P partenza, A arrivo
    cin >> P;
    for (int i = 0; i < M; i++){
        int p, a;
        cin >> p >> a;
        adj[p-1].push_back(a);
    }
    int s; cin >> s; // start
    int m=0;
    queue<int> q;
    q.push(s);
    vector<int> d(N,1e9);
    d[s] = 0;
    while(!q.empty()){
        int v = q.front();
        q.pop();
        for(int& a : adj[v]){
            if (d[a]<1e9) continue;
            q.push(a);
            d[a]=d[v]+1;
        }
    }
}