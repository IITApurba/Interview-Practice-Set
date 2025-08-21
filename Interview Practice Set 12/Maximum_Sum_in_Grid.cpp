#include <bits/stdc++.h>
using namespace std;

#define int long long

int kadens(vector<int> &arr)
{
    int max_sum = arr[0];
    int current_sum = arr[0];
    for (int i = 1; i < arr.size(); i++)
    {
        current_sum = max(arr[i], current_sum + arr[i]);
        max_sum = max(max_sum, current_sum);
    }
    return max_sum;
}

void solve()
{
    int n, m;
    cin >> n >> m;
    vector<vector<int>> grid(n, vector<int>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> grid[i][j];

    if (n > m)
    {
        vector<vector<int>> transposed(m, vector<int>(n));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                transposed[j][i] = grid[i][j];

        swap(n, m);
        grid = transposed;
    }

    int max_sum = LLONG_MIN;

    // Fix left and right columns
    for (int left = 0; left < m; left++)
    {
        vector<int> temp(n, 0); // Temporary row sum between columns [left...right]

        for (int right = left; right < m; right++)
        {
            for (int i = 0; i < n; i++)
                temp[i] += grid[i][right]; // Add current column to temp

            max_sum = max(max_sum, kadens(temp)); // Apply Kadane on the row-sum array
        }
    }

    cout << max_sum << '\n';
}

// time complexity: O(n * m^2)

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
