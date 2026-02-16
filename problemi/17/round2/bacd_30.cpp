#include<bits/stdc++.h>
using namespace std;
int main()
{
    int mod = 1e9 + 7;
    int n; cin >> n; 
    vector<int> v(n);
    for(int i = 0; i < n; i++)  
        cin >> v[i];

    int b = 1, a = 0, c = 2, d = 3;
    int ans = 0;
    while(true)
    {
        while(v[b] >= v[a] && b <= n-4)
        {
            b++;
            c= b+1;
            d = c+1;
        }
        while(v[a] >= v[c] && c <= n-3)
        {
            c++;
            d = c+1;
        }

        if(v[b] < v[a] && v[a] < v[c] && v[c] < v[d])
        {
            ans++;
            ans %= mod;
        }
        

        if(d+1 < n)
        {
            d++;
        }
        else
        {
            if(c+1 <= n-2)
            {
                c++;
                d = c+1;
            }
            else
            {
                if(b+1 <= n-3)
                {
                    b++;
                    c = b+1;
                    d = c+1;
                }
                else
                {
                    if(a+1 <= n-4)
                    {
                        a++; 
                        b = a+1;
                        c = b+1;
                        d = c+1;
                    }
                    else    
                        break;
                }
            }
        }
    }


    cout << ans << endl;
}