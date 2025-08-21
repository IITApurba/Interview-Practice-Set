
#include <bits/stdc++.h>
using namespace std;

int countOnes(const string &s)
{
    return count(s.begin(), s.end(), '1');
}
int countZeros(const string &s)
{
    return count(s.begin(), s.end(), '0');
}

int ones[101];
int zeros[101];
int dp[101][101][101];
int n, x, y;

int rec(int i, int x, int y, int n)
{
    if (i == n)
    {
        return 0;
    }
    if (dp[i][x][y] != -1)
    {
        return dp[i][x][y];
    }

    int ans = rec(i + 1, x, y, n);

    if (x >= zeros[i] && y >= ones[i])
    {
        ans = max(ans, 1 + rec(i + 1, x - zeros[i], y - ones[i], n));
    }

    return dp[i][x][y] = ans;
}

int findMaxSubset(vector<string> &v, int x, int y)
{
    n = v.size();
    for (int i = 0; i < n; i++)
    {
        ones[i] = countOnes(v[i]);
        zeros[i] = countZeros(v[i]);
    }

    memset(dp, -1, sizeof(dp));

    int ans = rec(0, x, y, n);

    return ans;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    cin >> n >> x >> y;
    vector<string> v(n);
    for (auto &i : v)
    {
        cin >> i;
    }
    cout << findMaxSubset(v, x, y) << '\n';
    return 0;
}
