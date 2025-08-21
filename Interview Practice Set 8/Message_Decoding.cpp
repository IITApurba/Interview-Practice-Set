#include <bits/stdc++.h>
using namespace std;
#ifndef ONLINE_JUDGE
#include <D:/debug.cpp>
#endif

#define int long long

const int mod = 1e9 + 7;

string s;
int n;
int dp[100005];

int rec(int i)
{
    if (i >= n)
        return 1; // Reached the end of the string

    if (dp[i] != -1)
        return dp[i];

    int ans = 0;

    // Single digit decoding
    if (s[i] != '0')
    {
        ans += rec(i + 1);
        ans %= mod;
    }

    // Two digit decoding
    if (i + 1 < n && s[i] != '0' && (s[i] - '0') * 10 + (s[i + 1] - '0') <= 26)
    {
        ans += rec(i + 2);
        ans %= mod;
    }

    return dp[i] = ans;
}

void solve()
{
    cin >> s;
    n = s.size();

    memset(dp, -1, sizeof(dp));

    int ans = rec(0);

    cout << ans << "\n";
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