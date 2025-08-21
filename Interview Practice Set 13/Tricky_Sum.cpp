#include <bits/stdc++.h>
using namespace std;
#ifndef ONLINE_JUDGE
#include <D:/debug.cpp>
#endif

#define int long long

int bitwiseSum(int a, int b)
{
    unsigned int ua = static_cast<unsigned int>(a);
    unsigned int ub = static_cast<unsigned int>(b);

    while (ub != 0)
    {
        unsigned int carry = (ua & ub) << 1;
        ua = ua ^ ub;
        ub = carry;
    }

    // If the result is more than INT_MAX, convert it to signed int (2's complement)
    if (ua <= INT_MAX)
        return ua;
    return static_cast<int>(ua) - (1LL << 32);
}

void solve()
{
    int a, b;
    cin >> a >> b;
    cout << bitwiseSum(a, b) << '\n';
}

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t;
    cin >> t;
    while (t--)
        solve();

    return 0;
}
