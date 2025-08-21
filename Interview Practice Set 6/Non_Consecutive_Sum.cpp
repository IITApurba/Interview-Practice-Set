#include <bits/stdc++.h>
using namespace std;
#ifndef ONLINE_JUDGE
#include <D:/debug.cpp>
#endif

#define int long long

int n;
int a[100001];
int dp[100001];


int rec(int i)
{
    if (i >= n)
        return 0;
    if (dp[i] != -1)
        return dp[i];

    int take = a[i] + rec(i + 2);
    int notTake = rec(i + 1);

    return dp[i] = max(take, notTake);
}

void solve()
{
    cin >> n;
    for (int i = 0; i < n; i++)
        cin >> a[i];

    memset(dp, -1, sizeof(dp));

    cout << rec(0) << "\n";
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