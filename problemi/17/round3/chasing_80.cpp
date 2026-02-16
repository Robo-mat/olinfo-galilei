#include<bits/stdc++.h>
using namespace std;
int main()
{
    float xc, yc, vc, xp, yp, vp; cin >> xc >> yc >> vc >> xp >> yp >> vp;
    char c; cin >> c;



    float dist = (abs(xc-xp) + abs(yc-yp));
    dist /= vc;
    cout << ceil(dist);


    
    
/*
    if(dx == 0 && dy == 0)
    {
        cout << "0";
        return 0;
    }

    if(vp == 0)
    {
        if(vc > 0)
        {
            cout << ceil(((float)(dx+dy)/vc));
        }
        else
            cout << "-1";
        return 0;
    }

    float time = 0;
    if(c == 'R' || c == 'L')
    {
        time = (float)dy/(float)vc;
        xp += (c == 'R' ? time * vp : -1 * time*vp);
        if(vp >= vc && ((c == 'R' && xp > xc)||(c == 'L' && xp < xc)))
        {
            cout << "-1";
            return 0;
        }
        else
        {
            if((c == 'R' && xp < xc)||(c == 'L' && xp > xc))
            {
                time += ((float)abs(xc - xp)/ (float)(vc + vp));
            }
            else
            {
                time += (float)abs(xp - xc) / (float)(vc - vp);
            }
            
            cout << ceil(time) << "\n";
            return 0;
        }
    }
    else if(c == 'U' || c == 'D')
    {
        time = (float)dx/(float)vc;
        yp += (c == 'U' ? time * vp : -1 * time*vp);
        if(vp >= vc && ((c == 'U' && yp > yc)||(c == 'D' && yp < yc)))
        {
            cout << "-1";
            return 0;
        }
        else
        {
            if((c == 'U' && yp < yc)||(c == 'D' && yp > yc))
            {
                time += ((float)abs(yc - yp)/ (float)(vc + vp));
            }
            else
            {
                time += (float)abs(yp - yc) / (float)(vc - vp);
            }
            cout << ceil(time) << "\n";
        }
    }*/

    return 0;
}