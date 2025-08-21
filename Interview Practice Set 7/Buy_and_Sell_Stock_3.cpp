#include <bits/stdc++.h>
using namespace std;

#define int long long

const int N = 1e5 + 5;

int n;
vector<int> a;

int dp[N][2][3];

int recur(int i, int canBuy, int txnLeft)
{
    if (i == n || txnLeft == 0)
        return 0;

    if (dp[i][canBuy][txnLeft] != -1)
        return dp[i][canBuy][txnLeft];

    int profit = 0;
    
    if (canBuy)
    {
        // Option 1: Buy
        profit = max(profit, -a[i] + recur(i + 1, 0, txnLeft));
        // Option 2: Skip
        profit = max(profit, recur(i + 1, 1, txnLeft));
    }
    else
    {
        // Option 1: Sell
        profit = max(profit, a[i] + recur(i + 1, 1, txnLeft - 1));
        // Option 2: Skip
        profit = max(profit, recur(i + 1, 0, txnLeft));
    }

    return dp[i][canBuy][txnLeft] = profit;
}

void solve()
{
    cin >> n;
    a.resize(n);

    for (auto &x : a)
        cin >> x;

    memset(dp, -1, sizeof(dp));
    cout << recur(0, 1, 2) << "\n";
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;
    while (t--)
        solve();

    return 0;
}
