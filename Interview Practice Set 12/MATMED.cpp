
#include <bits/stdc++.h>
using namespace std;

int MedianInMatrix(vector<vector<int>> &a)
{
    // Complete the function
    int n = a.size();
    int m = a[0].size();
    int low = INT_MAX, high = INT_MIN;
    for (int i = 0; i < n; i++)
    {
        low = min(low, a[i][0]);
        high = max(high, a[i][m - 1]);
    }
    int medianPos = (n * m + 1) / 2;
    while (low < high)
    {
        int mid = low + (high - low) / 2;
        int count = 0;

        for (int i = 0; i < n; i++)
        {
            count += upper_bound(a[i].begin(), a[i].end(), mid) - a[i].begin();
        }

        if (count < medianPos)
            low = mid + 1;
        else
            high = mid;
    }
    return low;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> a(n, vector<int>(m));

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> a[i][j];

    cout << MedianInMatrix(a) << "\n";

    return 0;
}
