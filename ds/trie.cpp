/*
Trie: struttura dati per cercare efficientemente corrispondenze tra un dizionario di stringhe e una stringa data

Difficoltà: ***
Importanza: ***

teoria:
 - pdf di Carlin, pag. 16
 - https://training.olinfo.it/cph.pdf#page=253

problemi:
 - https://cses.fi/problemset/task/1731
 - https://training.olinfo.it/task/icecream
*/

#include <bits/stdc++.h>

using namespace std;

struct trie {
    struct node {
        bool flag;
        array<int, 26> n;

        node() {
            n.fill(-1);
        }
    };

    vector<node> T;

    trie() {
        T.emplace_back();
    }

    void add(const string &s){
        int i = 0, x;
        for(char c:s){
            x = c - 'a';

            if(T[i].n[x] == -1){
                T[i].n[x] = T.size();
                T.emplace_back();
            }

            i = T[i].n[x];
        }
        T[i].flag = 1;
    }

    bool search(const string &s) {
        int i = 0, x;
        for(char c:s){
            x = c-'a';

            if(T[i].n[x] == -1)
                return 0;

            i = T[i].n[x];
        }
        return T[i].flag;
    }
};

int main(){

    trie T;

    T.add("casa");
    T.add("casetta");
    T.add("cassa");
    T.add("casta");

    assert(!T.search("case"));
    assert(T.search("cassa"));

    T.add("case");
    assert(T.search("case") && T.search("casetta"));
}