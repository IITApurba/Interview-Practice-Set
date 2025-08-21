#include <bits/stdc++.h>
using namespace std;
#ifndef ONLINE_JUDGE
#include <D:/debug.cpp>
#endif

#define int long long

int n, m, o;
string s, t, u;

int dp[101][101][101];

int rec(int i, int j, int k)
{
    if (i == n || j == m || k == o)
        return 0;

    if (dp[i][j][k] != -1)
        return dp[i][j][k];

    int ans = 0;

    if (s[i] == t[j] && t[j] == u[k])
        ans = 1 + rec(i + 1, j + 1, k + 1);
    else
        ans = max({rec(i + 1, j, k), rec(i, j + 1, k), rec(i, j, k + 1)});

    return dp[i][j][k] = ans;
}

void solve()
{
    cin >> s >> t >> u;
    n = s.size();
    m = t.size();
    o = u.size();

    memset(dp, -1, sizeof(dp));

    int ans = -1;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            for (int k = 0; k < o; k++)
            {
                ans = max(ans, rec(i, j, k));
            }
        }
    }

    cout << ans << "\n";
}

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t = 1;
    cin >> t;

    while (t--)
        solve();

    return 0;
}