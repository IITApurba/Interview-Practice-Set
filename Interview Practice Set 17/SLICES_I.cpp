#include <bits/stdc++.h>
using namespace std;

int dp[100005], a[100005], n;

#define int long long

int rec(int i)
{
    if (i < 2)
        return 0;
    if (dp[i] != -1)
        return dp[i];

    int res = 0;
    if (a[i] - a[i - 1] == a[i - 1] - a[i - 2])
        res = 1 + rec(i - 1);

    return dp[i] = res;
}

long long findArithmeticSeq(int n)
{
    // add code here
    memset(dp, -1, sizeof(dp));

    int ans = 0;
    for (int i = 2; i < n; i++)
        ans += rec(i);

    return ans;
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    cin >> n;
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    cout << findArithmeticSeq(n) << '\n';
    return 0;
}