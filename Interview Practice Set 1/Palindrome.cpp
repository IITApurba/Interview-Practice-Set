#include <bits/stdc++.h>
using namespace std;

string S;
int ispal(int x, int y)
{
    for (int i = x, j = y; i <= j; i++, j--)
    {
        if (S[i] != S[j])
        {
            return 0;
        }
    }
    return 1;
}

void solve()
{
    cin >> S;
    int n = S.size();
    int flag = 1;
    for (int i = 0, j = n - 1; i <= j; i++, j--)
    {
        if (S[i] != S[j])
        {
            if (!(ispal(i + 1, j) || ispal(i, j - 1)))
            {
                flag = 0;
            }
            break;
        }
    }
    if (flag)
        cout << "Y\n";
    else
        cout << "N\n";
}
signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int t;
    cin >> t;
    while (t--)
    {
        solve();
    }
}