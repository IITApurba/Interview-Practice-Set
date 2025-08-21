#include <bits/stdc++.h>
using namespace std;
#ifndef ONLINE_JUDGE
#include <D:/debug.cpp>
#endif

#define int long long

void solve()
{
    int n;
    cin >> n;
    
    string factorial = "1";

    for (int i = 2; i <= n; ++i)
    {
        int carry = 0;
        for (int j = factorial.size() - 1; j >= 0; --j)
        {
            int product = (factorial[j] - '0') * i + carry;
            factorial[j] = (product % 10) + '0';
            carry = product / 10;
        }
        while (carry > 0)
        {
            factorial.insert(factorial.begin(), (carry % 10) + '0');
            carry /= 10;
        }
    }

    cout << factorial << "\n";
}

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t = 1;

    while (t--)
        solve();

    return 0;
}