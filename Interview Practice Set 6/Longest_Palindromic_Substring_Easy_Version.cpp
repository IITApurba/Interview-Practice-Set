#include <bits/stdc++.h>
using namespace std;

#define int long long

string s;
int n;
int dp[1001][1001];

int rec(int i, int j)
{
    if (i > j)
        return 0;
    if (i == j)
        return 1;
    if (dp[i][j] != 0)
        return dp[i][j];

    int ans = 0;

    if (s[i] == s[j])
        ans = 2 + rec(i + 1, j - 1);
    else
        ans = max(rec(i + 1, j), rec(i, j - 1));

    return dp[i][j] = ans;
}

string longest_palindromic_substring()
{
    int maxLength = 0;
    int start = 0;

    for (int i = 0; i < n; i++)
    {
        for (int j = i; j < n; j++)
        {
            if (rec(i, j) == (j - i + 1))
            {
                if (j - i + 1 > maxLength)
                {
                    maxLength = j - i + 1;
                    start = i;
                }
            }
        }
    }

    return s.substr(start, maxLength);
}

void solve()
{
    cin >> s;
    n = s.size();
    memset(dp, 0, sizeof(dp));

    rec(0, n - 1);

    string ans = longest_palindromic_substring();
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