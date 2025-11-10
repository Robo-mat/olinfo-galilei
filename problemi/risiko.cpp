#include <bits/stdc++.h>
using namespace std;

int main ()
{
    int t; cin >> t;

    for(int i = 0; i < t; i++)
    {
        int a,b;
        cin >> a >> b;

        int d = a-b;
        if(d < 0)
        {
            cout << "filippo\n";
        }
        else if(d == 0)
        {
            if(a <= 3)
                cout << "draw\n";
            else
                cout << "filippo\n";
        }
        else
        {
            if(b <= 2*d)
            {
                cout << "tommaso\n";
            }
            else if(b <= 3+2*d)
            {
                cout << "draw\n";
            }
            else 
            {
                cout << "filippo\n";
            }
        }
    }
    return 0;
}