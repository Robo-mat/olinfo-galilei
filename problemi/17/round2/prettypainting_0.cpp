#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main ()
{
    int n; cin >> n;
    vector<ll> k(n), p(n-1), w(n-1);
    ll ans = 0;

    for(int i = 0; i < n; i++)
        cin >> k[i];
    for(int i = 0; i < n-1; i++)
        cin >> p[i];
    for(int i = 0; i < n-1; i++)
        cin >> w[i];



    
    //è una linea diritta
    for(int i = 0; i < n-1; i++)
    {
        if(k[i] == 0)
            continue;
        
        if(k[i] >= 1 && k[i+1] > 1)
        {
            ans += w[i];
            k[i]--;
            k[i+1]--;
            continue;
        }
        else
        {
            if(i+2 <= n-1)
            {
                if(w[i] >= w[i+1])
                {
                    ans+= w[i];
                    k[i]--;
                    k[i+1]--;
                }
                else
                {
                    ans+= w[i+1];
                    k[i+1]--;
                    k[i+2]--;
                }
            }
        }

    }
   
    cout << ans << endl;
   return 0;
}