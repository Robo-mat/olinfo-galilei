#include <bits/stdc++.h>

#define forall(i, s, e) for(int i=(s); i<(e); i++)

using namespace std;

using vi = vector<int>;

int main() {

    cin.tie(0);
    ios_base::sync_with_stdio(0);

    int N, M;
    cin>>N>>M;

    string Mp;
    string s;

    forall(i, 0, N) {
        cin>>s;
        Mp += s;
    }

    auto near = [&](int i) -> vi {
        vi v;
        int x = i%M, y=i/M;
        if(y>0) v.push_back(i-M);
        if(y<N-1) v.push_back(i+M);
        if(x>0) v.push_back(i-1);
        if(x<M-1) v.push_back(i+1);
        return v;
    };
    
    auto dfs = [&](auto dfs, int i) -> void {
        Mp[i] = '2';

        for(int c:near(i)) {
            if(Mp[c] == '?') Mp[c] = '0';
            else if(Mp[c] == '1') dfs(dfs, c);
        }
    };

    int ans = 0;

    forall(i, 0, N*M) {
        if(Mp[i] != '1') continue;
        ans++;
        dfs(dfs, i);
    }

    vi match(N*M, -1);
    vector<bool> V(N*M, 0);

    auto dfs2 = [&](auto dfs2, int i) -> bool {
        if(V[i]) return 0;
        V[i] = 1;

        for(int c:near(i)) {
            if(Mp[c] != '?') continue;

            if(match[c] == -1 || dfs2(dfs2, match[c])) {
                match[i] = c;
                match[c] = i;
                return 1;
            }
        }

        return 0;
    };

    int holes = 0;
    int msz = 0;

    forall(i, 0, N*M) {
        if(Mp[i] != '?') continue;
        holes++;
        
        int x = i%M, y=i/M;
        if((x+y)%2) continue;
        
        V.assign(N*M, 0);
        if(match[i] == -1)
            msz += dfs2(dfs2, i);
    }

    ans += holes-msz;
    
    /*forall(i, 0, N) {
        cout<<Mp.substr(i*M, M)<<"\n";
    }
    forall(i, 0, N*M) 
        if(Mp[i] == '?') cerr<<i<<" "<<match[i]<<"\n";
    */

    cout<<ans<<"\n";
}