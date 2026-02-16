#include<bits/stdc++.h>
using namespace std;
int main()
{
    int n, k, t;
    cin >> n >> k >> t;
    vector<int> v(k);
    for(int i = 0; i < k; i++)
        cin >> v[i];

    float min = (float)n*((float)67/100);
    min=ceil(min);
    int curr = 0;
    for(int i = 0; i < k; i++)
    {
        if(v[i] >= min)
            curr++;
        else
            curr = 0;
        if(curr == t)
        {

            cout << i+2-curr << "\n";
            return 0;
        }
    }
    cout << "-1";
    return 0;
}