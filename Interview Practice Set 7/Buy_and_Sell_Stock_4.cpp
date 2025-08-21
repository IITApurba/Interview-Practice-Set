
#include <bits/stdc++.h>
using namespace std;

#define IOS                  \
    ios::sync_with_stdio(0); \
    cin.tie(0);              \
    cout.tie(0);

/*
You are given N integers, the price of a given stock on each day. You can buy and sell at most K stocks. You cannot buy a stock before you sell the previous stock. You cannot sell a stock before you buy one. You have to find the maximum profit you can make by buying and selling stocks.
*/

long long BuyAndSellStock(vector<int> &a, int k)
{
    // Complete the function
    int n = a.size();
    if (n == 0 || k == 0)
        return 0;
    if (k >= n / 2)
    {
        long long maxProfit = 0;
        for (int i = 1; i < n; ++i)
        {
            if (a[i] > a[i - 1])
                maxProfit += a[i] - a[i - 1];
        }
        return maxProfit;
    }
    vector<vector<long long>> dp(k + 1, vector<long long>(n, 0));
    for (int i = 1; i <= k; ++i)
    {
        long long maxDiff = -a[0];
        for (int j = 1; j < n; ++j)
        {
            dp[i][j] = max(dp[i][j - 1], a[j] + maxDiff);
            maxDiff = max(maxDiff, dp[i - 1][j] - a[j]);
        }
    }
    return dp[k][n - 1];
}

int main()
{
    IOS int t;
    cin >> t;
    while (t--)
    {
        long long n, k;
        cin >> n >> k;

        vector<int> a(n);
        for (long long i = 0; i < n; ++i)
            cin >> a[i];

        cout << BuyAndSellStock(a, k) << "\n";
    }
    return 0;
}
