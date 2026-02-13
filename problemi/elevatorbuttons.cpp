#include <bits/stdc++.h>

using namespace std;

int main() 
{
    int lo, hi, pos;
    cin >> lo >> hi >> pos;

    string pressedButtons;
    cin >> pressedButtons;

    int ans = 0;
    for(char c : pressedButtons)
    {
        if(c=='0')pos = 0;
        else if(c=='U')pos++;
        else if(c=='D')pos--;
        if(pos < lo || pos > hi)
        {
            cout << "error";
            return 0;
        }
        ans = pos;
    }

    cout << ans << '\n';

    return 0;
}
